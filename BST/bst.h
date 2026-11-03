#ifndef BST_H
#define BST_H

typedef struct Node{
    int chave;
    struct Node* esq;
    struct Node* dir;
}node;

node* CriarNode(int chave);
node* ProcurarNode(node* raiz,int chave);
node* InserirNode(node* raiz,int chave);
node* RemoverNode(node* raiz, int chave);
void preorder(node* raiz);
void emordem(node* raiz);
void posordem(node* raiz);


#endif // !1#define