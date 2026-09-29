#ifndef LISTA_H
#define LISTA_H
    typedef struct tipoelemento{
        int chave;
        int item;
        Elemento* prox;
    }Elemento;

    typedef struct tipolista{
        Elemento* primeiro;
        Elemento* ultimo;
        int tamanho;
    }Lista;

    Lista CriaListaVazia();
    void InsereFinal(Lista* lista, int num, int chave);
    int ListaVazia(Lista* lista);
    void RemoveItem(Lista* lista, int item);
    void ImprimeLista(Lista* lista);
    void DeletaLista(Lista* lista);

#endif