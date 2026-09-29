#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

Pilha CriarPilha(){
    Pilha pilha;
    pilha.topo = 0;
    return pilha;
}

int PilhaVazia(Pilha pilha){
    if(pilha.topo == 0){
        return 1;
    }
    return 0;
}

void ImprimirPilha(Pilha pilha){
    for(int i = 0; i < pilha.topo; i++){
        printf("Chave: %d\n", pilha.elemento[i].chave);
        printf("Item: %d\n\n", pilha.elemento[i].item);
    }
}

void DestruirPilha(Pilha* pilha){
    pilha->topo = 0;
}

void Empilhar(Pilha* pilha, Elemento elemento){
    if(pilha->topo == MAX_TAM){
        printf("Pilha Cheia!!");
        return;
    }else{
        pilha->topo++;
        pilha->elemento[pilha->topo - 1] = elemento;
    }
}

Elemento Desempilhar(Pilha* pilha, Elemento* elemento){
    if(PilhaVazia(*pilha) == 1){
        printf("Pilha Vazia!!");
        Elemento vazio = {0, 0};
        return vazio;
    }else{
        *elemento = pilha->elemento[pilha->topo - 1];
        pilha->topo -= 1;
        return *elemento;
    }

}