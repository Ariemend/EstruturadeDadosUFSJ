#include <stdio.h>
#include <stdlib.h>
#include "ps.h"

tabela* CriaTabela(){
    tabela* tab = malloc(sizeof(tabela));
    tab->tam = 0;
    return tab;
}
void LiberaTabela(tabela* tab){
    free(tab);
}
void InsereTabela(tabela* tab, dict registro){
    if(tab->tam == MAXTAM){
        printf("Tabela Cheia!!");
    }else{
    tab->item[tab->tam + 1] = registro;
    tab->tam++;       
    }
}

int PesquisaSequencial(tabela* tab, int chave){
    if(tab->tam == 0){
        printf("Tabela Vazia");
        return -1;
    }else{
        for(int i = 1; i < tab->tam; i++){
            if(tab->item[i].chave == chave){
                return i;
            }
        }
    }
}

int PesquisaSentinela(tabela* tab, int chave){
    tab->item[0].chave = chave;
    int i = tab->tam;
    while(tab->item[i].chave != chave){
        i--;
    }
    if(i == 0){
        return -1;
    }
    return i;
}

int PesquisaBinaria(tabela* tab, int chave){
    int i, esq, dir;
    esq = 1; 
    dir = tab->tam; //esq e dir sao as pontas das partes da tabela que estamos analisando
    if(tab->tam == 0){
        return 0;
    }
    else{
        do{
            i = (esq + dir) / 2; //Calcula o ponto do meio em referencia as duas pontas
            if(chave > tab->item[i].chave){
                esq = i + 1; //Se a chave for maior que a do meio, a esquerda passa a ser o meio + 1
            }else{           //nao é so meio pq ele vai ser checado
                dir = i - 1;//Mesma ideia para direita, soq se a chave for menor
            }
        
        }while(chave != tab->item[i].chave && esq <= dir); //Verifica se a chave é igual, e quebra o loop
        if(chave == tab->item[i].chave){ // também ve se a direita é maior que a esquerda (so ocorre quando a chave nao existe)
            return i;
        }else{
            return 0;
        }
    }
}