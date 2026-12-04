#ifndef ORD_H
#define ORD_H

#define MAX_TAM 1000

typedef struct tabela{
    int elemento[MAX_TAM];
    int tamanho;
}Tabela;

void Selection_Sort(Tabela* tabela);

void Insertion_Sort(Tabela* tabela);

void Shell_Sort(Tabela* tabela);

int Particionar(Tabela* tabela, int inicio, int final);
void Quick_Sort(Tabela* tabela,int inicio, int final);

void heapify(Tabela* tabela, int n, int i);
void Heap_Sort(Tabela* tabela);

void merge(Tabela* tabela, int esq, int meio, int dir);
void Merge_Sort(Tabela* tabela,int esq, int dir);
#endif // !ORD_H
