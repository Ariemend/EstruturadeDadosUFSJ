#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

Lista CriaListaVazia(){
    Lista lista;
    lista.primeiro = malloc(sizeof(Elemento));
    lista.primeiro->prox = NULL;
    lista.ultimo = lista.primeiro;
    lista.tamanho = 0;
    return lista;
}

void InsereFinal(Lista* lista, int item, int chave){
    lista->ultimo->prox = malloc(sizeof(Elemento));
    lista->ultimo = lista->ultimo->prox;
    lista->ultimo->prox = NULL;
    lista->ultimo->item = item;
    lista->ultimo->chave = chave;
    lista->tamanho += 1;
}


int ListaVazia(Lista* lista){
    if(lista->tamanho == 0){
        return 1;
    }   //Retorna 1 se for vazia e retorna 0 se não for
    return 0;
}

void RemoveItem(Lista* lista, int chave){
    int removido = 0;
    Elemento* proximo = lista->primeiro->prox;
    Elemento* anterior = lista->primeiro;

    while(removido == 0){
        if(proximo->prox == NULL){
            printf("item não encontrado");
            return 0;
        }
        if(proximo->chave == chave){
            anterior->prox = proximo->prox;
            free(proximo);
            lista->tamanho -= 1;
            removido = 1;
        }else{
            anterior = proximo;
            proximo = proximo->prox;
        }

    }
}

void ImprimeLista(Lista* lista){
    Elemento* aux = lista->primeiro->prox;
    while (aux != NULL){
        printf("Chave: %d\nItem: %d\n\n", aux->chave, aux->item);
        aux = aux->prox;
    }
}

void DeletaLista(Lista* lista){
    Elemento* aux = lista->primeiro;
    while (aux != NULL){
        Elemento* temp = aux;
        aux = aux->prox;
        free(temp);
    }
}