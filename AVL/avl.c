#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

node* CriarNode(int chave)
{
    node* node = malloc(sizeof(node));
    node->chave = chave;
    node->esq = NULL;
    node->dir = NULL;
    node->altura = 1;
    return node;
}
int AlturadaNode(node* node)
{
    if(node == NULL){
        return 0;
    }
    return node->altura;
}
int FBdaNode(node* node)
{
    if(node == NULL){
        return 0;
    }
    return AlturadaNode(node->esq) - AlturadaNode(node->dir);
}
int max(int a, int b)
{
    if(a >= b){
        return a;
    }else if(b > a){
        return b;
    }
}
node* RotacaoDireita(node* x)
{
    node* y = x->esq;
    node* temp = y->dir;

    x->esq = temp;
    y->dir = x;

    y->altura = 1 + max(AlturadaNode(y->dir), AlturadaNode(y->esq));
    x->altura = 1 + max(AlturadaNode(x->dir), AlturadaNode(x->esq));
    return y;
}
node* RotacaoEsquerda(node* x)
{
    node* y = x->dir;
    node* temp = y->esq;

    x->dir = temp;
    y->esq = x;

    y->altura = 1 + max(AlturadaNode(y->dir), AlturadaNode(y->esq));
    x->altura = 1 + max(AlturadaNode(x->dir), AlturadaNode(x->esq));
    return y;
}
node* InserirAVL(node* raiz, int chave)
{
    //Inserir a chave
    if(raiz == NULL){
        return CriarNode(chave);
    }
    if(chave < raiz->chave){
        raiz->esq = InserirAVL(raiz->esq, chave);
    }else if(chave > raiz->chave){
        raiz->dir = InserirAVL(raiz->dir, chave);
    }else{
        return raiz; // Se a chave já existir na AVL
    }
    //Atualizar a altura
    raiz->altura = max(AlturadaNode(raiz->dir),AlturadaNode(raiz->esq));

    //Pegar o FB e determinar o caso de balancemento
    int balanceamento = FBdaNode(raiz);

    //Caso LL
    if(balanceamento > 1 && chave < raiz->esq->chave){
        return  raiz = RotacaoDireita(raiz);
    }
    //Caso RR
    if(balanceamento < -1 && chave > raiz->dir->chave){
        return  raiz = RotacaoEsquerda(raiz);
    }
    //Caso LR
    if(balanceamento > 1 && chave > raiz->esq->chave){
        raiz->esq = RotacaoEsquerda(raiz->esq);
        return  raiz = RotacaoDireita(raiz);
    }
        if(balanceamento < -1 && chave > raiz->dir->chave){
        raiz->esq = RotacaoDireita(raiz->dir);
        return raiz = RotacaoEsquerda(raiz);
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