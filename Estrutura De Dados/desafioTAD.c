#include <stdio.h>
#include <stdlib.h>

//Apesar de me deixar um pouco triste, acho que terei que limitar o tamanho dos conjuntos, para que eu tenha um tamanho fixo
//das structs, pq eu não faço ideia de como operar uma array dinamica de itens que em si são dinamicos, me soa como um pesadelo

typedef struct
{
    int items[30];
    int size
}Conjunto;

//Criar Conjunto Vazio
//Eu imagino que seria um array dinamico de conjuntos pra guardar os dados de todos os conjuntos que podem ser criados?
//Acho que a função receberia um conjunto e retornaria o indice da lista?
int Criar_Conjunto(lista)
{

}

//Inserir Inteiro
//O usuario insere o indice o indice da lista de conjuntos e o inteiro que quer adicionar ao conjunto
//A função checa se existe o conjunto, e se ele já tem um número igual dentro dele
void Inserir_Inteiro(){

}

//União de dois conjuntos
//O usuario insere o indice dos dois conjuntos que quer unir (ordem não importa nesse caso) e a função checa inteiro por inteiro
//Se tem repetidos ou não, se tiver, so coloca eles uma vez no novo conjunto.
void Unir_Conjuntos(){

}

//Listar conjunto
//O usuário fala o indice e o programa fala o conjunto desse indice, fácil
void Listar_Conjunto(){

}

//Destruir Conjunto
//O usúario fala o indice e a função remove o conjunto daquele índice da lista
void Destruir_Conjunto(){

}

int main(){
    int tamanho = 0;
    Conjunto* lista = malloc(sizeof(Conjunto) * tamanho);
    printf("Bem vindo a Demo de TAD (Tipos abstratos de dados)\n");
    printf("O que você deseja fazer?\n");
    printf("[C]riar um Conjunto | [I]nserir um Inteiro | [U]nir dois Conjuntos | [L]istar um Conjunto | [D]estruir um Conjunto\n");
    char escolha;
    scanf("%c", &escolha);
    if(escolha == 'C'){
        Criar_Conjunto(lista);
    }else if(escolha == 'I'){
        Inserir_Inteiro();
    }else if(escolha == 'U'){
        Unir_Conjuntos();
    }else if(escolha == 'L'){
        Listar_Conjunto();
    }else if(escolha == 'D'){
        Destruir_Conjunto();
    }

}
