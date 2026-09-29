#include <stdio.h>
#include <stdlib.h>
#include "Fila.h"

Fila CriarFila(){
    Fila fila;
    fila.frente = 0;
    fila.tras = 0;
    fila.quantidade = 0;
    return fila;
}

int FilaVazia(Fila fila){
    if(fila.quantidade == 0){
        return 1;
    }
    return 0;
}

int FilaCheia(Fila fila){
    if(fila.quantidade == TAM_MAX){
        return 1;
    }
    return 0;
}

void DestruirFila(Fila* fila){
    fila->frente = 0;
    fila->tras = 0;
}

void ImprimirFila(Fila fila){
    for(int i = fila.frente; i < fila.tras; i++){
        printf("Chave: %d\n", fila.elementos[i].chave);
        printf("Item: %d\n\n", fila.elementos[i].item);
    }
}

void Enfileirar(Fila* fila, Elemento elemento){
    if(FilaCheia(*fila) == 1){
        printf("Fila Cheia!!!");
        return;
    }
    fila->elementos[fila->tras] = elemento;
    fila->quantidade++;
    fila->tras = (fila->tras + 1) % TAM_MAX;
}

Elemento Desinfileirar(Fila* fila){
    if(FilaVazia(*fila) == 1){
        printf("Fila Vazia!!");
        Elemento vazio = {0,0};
        return vazio;
    }
    fila->frente = (fila->frente + 1) % TAM_MAX;
    fila->quantidade--;
    return fila->elementos[fila->frente - 1];
}