#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ordenacao.h"

void Selection_Sort(Tabela* tabela){
    for(int i = 0; i < tabela->tamanho; i++){
        int menor = i;
        for(int j = i; j < tabela->tamanho; j++){
            if(tabela->elemento[j] < tabela->elemento[menor]){
                menor = j;
            }
        }
        int aux = tabela->elemento[i];
        tabela->elemento[i] = tabela->elemento[menor];
        tabela->elemento[menor] = aux;
    }
}

void Insertion_Sort(Tabela* tabela){
    for(int i = 1; i < tabela->tamanho; i++){
        int chave = tabela->elemento[i];
        int j = i-1;
        while(j >= 0 && chave < tabela->elemento[j]){
            tabela->elemento[j+1] = tabela->elemento[j];
            j--;
        }
        tabela->elemento[j + 1] = chave;
    }
}

void Shell_Sort(Tabela* tabela){
    for(int gap = tabela->tamanho / 2; gap > 0; gap /= 2){
        for(int i = gap; i < tabela->tamanho; i++){
            int j = i;
            int aux = tabela->elemento[j]; // Começamos a analise do grupo no último elemento dele
            while(j >= gap && tabela->elemento[j - gap] > aux){ // Vamos voltando no grupo até achar a posição correta no grupo
                tabela->elemento[j] = tabela->elemento[j - gap]; // Vamos passando pra direita no grupo os elementos maiores
                j -= gap;
            }
            tabela->elemento[j] =  aux; // Coloca o elemento no lugar correto.
        }
    }
}


int Particionar(Tabela* tabela, int inicio, int final){
    int j = inicio, i = j-1;
    int pivo = tabela->elemento[final];
    for(j; j < final; j++){
        if(tabela->elemento[j] < pivo){
            i++;
            int aux = tabela->elemento[j];
            tabela->elemento[j] = tabela->elemento[i];
            tabela->elemento[i] = aux;          
        }
    }
    int aux = tabela->elemento[i + 1];
    tabela->elemento[i + 1] = tabela->elemento[final];
    tabela->elemento[final] = aux;
    return i + 1;
}
void Quick_Sort(Tabela* tabela,int inicio,int final){
    if (final > inicio){
        int pivo = Particionar(tabela, inicio, final);
        Quick_Sort(tabela,pivo + 1,final);
        Quick_Sort(tabela,inicio, pivo - 1);
    }
}

void heapify(Tabela* tabela, int n,int i){
    int esquerda = 2*i + 1;
    int direita = 2*i + 2;
    int maior = i;

    if(esquerda < n && tabela->elemento[esquerda] > tabela->elemento[maior]){
        maior = esquerda;
    }
    if(direita < n && tabela->elemento[direita] > tabela->elemento[maior]){
        maior = direita;
    }
    if(tabela->elemento[maior] != tabela->elemento[i]){
        int aux = tabela->elemento[maior];
        tabela->elemento[maior] = tabela->elemento[i];
        tabela->elemento[i] = aux;
        heapify(tabela,n,maior);
    }

}

void Heap_Sort(Tabela* tabela){
    for(int i = tabela->tamanho / 2 - 1; i >= 0; i--){
        heapify(tabela,tabela->tamanho,i);
    }
    for(int i = tabela->tamanho - 1; i > 0; i--){
        int aux = tabela->elemento[i];
        tabela->elemento[i] = tabela->elemento[0];
        tabela->elemento[0] = aux;

        heapify(tabela,i,0);
    }
}

void merge(Tabela* tabela, int esq, int meio, int dir){
    // Parte de copiar os dados dos sub-arranjos para não perde-los
    int n1 = meio - esq + 1;
    int n2 = dir - meio;
    int L[n1], R[n2];
    for(int i = 0; i < n1; i++){
        L[i] = tabela->elemento[esq + i];
    }
    for(int i = 0; i < n2; i++){
        R[i] = tabela->elemento[meio + 1 + i];
    }
    // Parte de juntar os sub-arranjos no arranjo principal
    int i = 0, j = 0, k = esq;
    while(i < n1 && j < n2){
        if(L[i] <= R[j]){
            tabela->elemento[k] = L[i];
            i++;
        }else{
            tabela->elemento[k] = R[j];
            j++;
        }
        k++;
    }
    while(i < n1){
        tabela->elemento[k] = L[i];
        i++;
        k++;
    }
        while(j < n2){
        tabela->elemento[k] = R[j];
        j++;
        k++;
    }
}
void Merge_Sort(Tabela* tabela, int esq, int dir){
    if(esq < dir){
        int meio = (esq + dir) / 2;

        Merge_Sort(tabela,esq,meio);
        Merge_Sort(tabela,meio + 1,dir);
        merge(tabela,esq,meio,dir);
    }
}