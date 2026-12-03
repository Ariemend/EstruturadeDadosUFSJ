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