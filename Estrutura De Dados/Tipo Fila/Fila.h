#ifndef FILA_H
#define FILA_H
#define TAM_MAX 1000

typedef struct tipoelemento{
    int chave;
    int item;
}Elemento;

typedef struct tipofila{
    Elemento elementos[TAM_MAX];
    int frente;
    int tras;
    int quantidade;
}Fila;

Fila CriarFila();
int FilaVazia(Fila fila);
int FilaCheia(Fila fila);
void DestruirFila(Fila* fila);
void ImprimirFila(Fila fila);
void Enfileirar(Fila* fila, Elemento elemento);
Elemento Desinfileirar(Fila* fila);

#endif // !FILA.H
 