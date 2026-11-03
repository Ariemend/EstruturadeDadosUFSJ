#include <stdio.h>
#include <stdlib.h>
#include "bst.h"

node* CriarNode(int chave)
{
    node* raiz = malloc(sizeof(node));
    raiz->chave = chave;
    raiz->dir = NULL;
    raiz->esq = NULL;
    return raiz;
}
node* ProcurarNode(node* raiz,int chave)
{
    if(raiz == NULL|| raiz->chave == chave){
        return raiz;
    }
    if(raiz->chave > chave){
        ProcurarNode(raiz->esq, chave);
    }
    ProcurarNode(raiz->dir, chave);
}

node* InserirNode(node* raiz,int chave)
{
    if(raiz == NULL){
        return CriarNode(chave);
    }
    if(chave < raiz->chave){
        raiz->esq = InserirNode(raiz->esq, chave);
    }else if(chave > raiz->chave){
        raiz->dir = InserirNode(raiz->dir, chave);
    }
    return raiz;
}
node* RemoverNode(node* raiz, int chave)
{
    //procurando o nodo
    if(raiz == NULL){
        printf("Registro Inexistente!");
        return;
    }
    if(chave < raiz->chave){
        raiz->esq = RemoverNode(raiz->esq, chave);
    }else if(chave > raiz->chave){
        raiz->dir = RemoverNode(raiz->dir, chave);
    }
    //removendo o nodo
    node* temp;
    if(raiz->dir == NULL){
        temp = raiz;
        raiz = raiz->esq;
        free(temp);
    }else if(raiz->esq == NULL){
        temp = raiz;
        raiz = raiz->dir;
        free(temp);
    }else if(raiz->esq != NULL && raiz->dir != NULL){
        temp = raiz->esq;
        while(temp->dir != NULL){
            temp = temp->dir;
        }
        raiz->chave = temp->chave;
        free(temp);
    }
    return raiz;
}
void preorder(node* raiz)
{
    if(raiz != NULL){
        printf("%d ",raiz->chave);
        preorder(raiz->esq);
        preorder(raiz->dir);
    }

}
void emordem(node* raiz){
    if(raiz != NULL){
       emordem(raiz->esq);
       printf("%d ", raiz->chave);
       emordem(raiz->dir); 
    }
}
void posordem(node* raiz){
    if(raiz != NULL){
        posordem(raiz->esq);
        posordem(raiz->dir);
        printf("%d ", raiz->chave);
    }
}