#ifndef PILHA_H
#define PILHA_H
#define MAX_TAM 1000

typedef struct tipoelemento{
    int chave;
    int item;
}Elemento;

typedef struct tipopilha{
    Elemento elemento[1000];
    int topo;
}Pilha;

Pilha CriarPilha();
int PilhaVazia(Pilha pilha);
void Empilhar(Pilha* pilha, Elemento elemento);
Elemento Desempilhar(Pilha* pilha, Elemento* elemento);
void ImprimirPilha(Pilha pilha);
void DestruirPilha(Pilha* pilha);


#endif // !PILHA_H