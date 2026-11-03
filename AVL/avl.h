#ifndef AVL_H
#define AVL_H

typedef struct node{
    int chave;
    struct node* esq;
    struct node* dir;
    int altura;
}node;

node* CriarNode(int chave);
int AlturadaNode(node* node);
int FBdaNode(node* node);
int max(int a, int b);
node* RotacaoDireita(node* y);
node* RotacaoEsquerda(node* x);
node* InserirAVL(node* raiz, int chave);
void preorder(node* raiz);
void emordem(node* raiz);
void posordem(node* raiz);

#endif // !AVL_H
