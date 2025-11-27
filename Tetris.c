#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

//========== STRUCT DA PEÇA =========//
typedef struct{
    char nome;
    int id;
} Peca;

//========== FILA CIRCULAR =========//
typedef struct{
    Peca vetor[TAM_FILA];
    int inicio, fim, qtd;
} Fila;

//========== PILHA =========//
typedef struct{
    Peca vetor[TAM_PILHA];
    int topo;
} Pilha;


//========== FUNÇÕES DA FILA =========//
void inicializarFila(Fila *f){
    f->inicio = f->fim = f->qtd = 0;
}

int filaVazia(Fila *f){ return f->qtd == 0; }
int filaCheia(Fila *f){ return f->qtd == TAM_FILA; }

void enqueue(Fila *f, Peca x){
    if(filaCheia(f)) return;
    f->vetor[f->fim] = x;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->qtd++;
}

Peca dequeue(Fila *f){
    Peca removida = {'-', -1};
    if(filaVazia(f)) return removida;

    removida = f->vetor[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->qtd--;
    return removida;
}

Peca* frenteFila(Fila *f){
    if(filaVazia(f)) return NULL;
    return &f->vetor[f->inicio];
}


//========== FUNÇÕES DA PILHA =========//
void inicializarPilha(Pilha *p){ p->topo = -1; }
int pilhaVazia(Pilha *p){ return p->topo == -1; }
int pilhaCheia(Pilha *p){ return p->topo == TAM_PILHA-1; }

void push(Pilha *p, Peca x){
    if(!pilhaCheia(p)) p->vetor[++p->topo] = x;
}

Peca pop(Pilha *p){
    if(pilhaVazia(p)) return (Peca){'-',-1};
    return p->vetor[p->topo--];
}

Peca* topoPilha(Pilha *p){
    if(pilhaVazia(p)) return NULL;
    return &p->vetor[p->topo];
}


//========== GERAR PEÇA AUTOMÁTICA =========//
Peca gerarPeca(int id){
    char formas[4]={'I','O','T','L'};
    Peca p;
    p.nome = formas[rand()%4];
    p.id = id;
    return p;
}


//========== EXIBIÇÃO DO ESTADO =========//
void mostrarEstado(Fila f, Pilha p){
    printf("\n================== ESTADO ATUAL ==================\n");
    printf("FILA: ");
    int i=f.inicio;
    for(int c=0;c<f.qtd;c++){
        printf("[%c %d] ", f.vetor[i].nome, f.vetor[i].id);
        i = (i+1)%TAM_FILA;
    }

    printf("\nPILHA (Topo->Base): ");
    for(int i=p.topo;i>=0;i--)
        printf("[%c %d] ", p.vetor[i].nome, p.vetor[i].id);

    if(pilhaVazia(&p)) printf("Vazia");
    printf("\n==================================================\n");
}



//========== FUNÇÃO PRINCIPAL ==========//
int main(){
    srand(time(NULL));

    Fila fila;
    Pilha pilha;
    int opcao, idGerado = 0;

    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Preencher fila inicial
    for(int i=0;i<TAM_FILA;i++)
        enqueue(&fila, gerarPeca(idGerado++));


    do{
        mostrarEstado(fila,pilha);

        printf("\nAÇÕES:");
        printf("\n1 - Jogar peça (remover da fila)");
        printf("\n2 - Reservar peça (fila -> pilha)");
        printf("\n3 - Usar peça reservada (pop)");
        printf("\n4 - Trocar topo da pilha com frente da fila");
        printf("\n5 - Trocar em bloco (3 da fila <-> 3 da pilha)");
        printf("\n0 - Encerrar");
        printf("\nEscolha: ");
        scanf("%d",&opcao);


        //------------------ JOGAR PEÇA ------------------//
        if(opcao==1){
            Peca jogada = dequeue(&fila);
            printf("\nPeça jogada: [%c %d]\n", jogada.nome, jogada.id);

            if(!filaCheia(&fila)) enqueue(&fila, gerarPeca(idGerado++));
        }


        //------------------ RESERVAR PEÇA ----------------//
        else if(opcao==2){
            if(pilhaCheia(&pilha))
                printf("\n❌ Pilha cheia, não é possível reservar!\n");
            else{
                Peca p = dequeue(&fila);
                push(&pilha,p);
                printf("\nPeça reservada: [%c %d]\n",p.nome,p.id);

                if(!filaCheia(&fila)) enqueue(&fila, gerarPeca(idGerado++));
            }
        }


        //------------------ USAR PEÇA DA PILHA -----------//
        else if(opcao==3){
            Peca usada = pop(&pilha);
            if(usada.id==-1) printf("\n❌ Nenhuma peça reservada.\n");
            else printf("\nPeça da reserva usada: [%c %d]\n",usada.nome,usada.id);
        }


        //------------------ TROCA 1x1 --------------------//
        else if(opcao==4){
            if(pilhaVazia(&pilha)) printf("\n❌ Não há peças na pilha!\n");
            else{
                Peca* topo = topoPilha(&pilha);
                Peca* frente = frenteFila(&fila);

                if(frente){
                    Peca temp = *frente;
                    *frente = *topo;
                    *topo = temp;
                    printf("\n🔁 Troca realizada entre topo e fila!\n");
                }
            }
        }


        //------------------ TROCA 3 PEÇAS ----------------//
        else if(opcao==5){
            if(pilha.qtd <=2 || fila.qtd <=2){
                printf("\n❌ É necessário ter pelo menos 3 peças em cada estrutura!\n");
            }else{
                Peca temp[3];

                // trocar primeiros 3 da fila
                for(int i=0;i<3;i++){
                    temp[i] = fila.vetor[(fila.inicio+i)%TAM_FILA];
                    fila.vetor[(fila.inicio+i)%TAM_FILA] = pilha.vetor[pilha.topo-i];
                }

                // substituir pilha
                for(int i=0;i<3;i++)
                    pilha.vetor[pilha.topo-i] = temp[i];

                printf("\n🔄 Troca múltipla realizada com sucesso!\n");
            }
        }

        else if(opcao!=0) printf("\nOpção inválida!\n");

    }while(opcao!=0);

    printf("\n🚪 Programa encerrado.\n");

    return 0;
}
