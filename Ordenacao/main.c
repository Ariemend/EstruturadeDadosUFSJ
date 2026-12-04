#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ordenacao.h"

#define REPETICOES 2000   /* quantas vezes cada ordenação é repetida para medir o tempo */
#define VALOR_MAX 10000   /* os elementos sorteados ficam entre 0 e VALOR_MAX - 1 */

typedef void (*Ordenador)(Tabela*);

/* Adaptadores para que todos os algoritmos tenham a mesma assinatura */
static void selection_wrapper(Tabela* t){
    Selection_Sort(t);
}

static void insertion_wrapper(Tabela* t){
    Insertion_Sort(t);
}

/* ATENCAO: ajuste as chamadas abaixo se as suas funcoes tiverem outro nome
 * ou outra assinatura (ex.: Quick_Sort(t, 0, t->tamanho - 1)). */
static void shell_wrapper(Tabela* t){
    Shell_Sort(t);
}

static void quick_wrapper(Tabela* t){
    Quick_Sort(t,0,t->tamanho - 1);
}

static void heap_wrapper(Tabela* t){
    Heap_Sort(t);
}

/* Lista de algoritmos: para incluir um novo, basta criar o wrapper e
 * adicionar uma linha aqui. O menu e a comparacao se ajustam sozinhos. */
typedef struct {
    const char* nome;
    Ordenador funcao;
} Algoritmo;

static const Algoritmo algoritmos[] = {
    {"Selection Sort", selection_wrapper},
    {"Insertion Sort", insertion_wrapper},
    {"Shell Sort",     shell_wrapper},
    {"Quick Sort",     quick_wrapper},
    {"Heap Sort",      heap_wrapper}
};

#define NUM_ALGORITMOS ((int)(sizeof(algoritmos) / sizeof(algoritmos[0])))

/* Gera uma tabela com tamanho aleatório (1 a MAX_TAM) e valores aleatórios */
static void gerar_tabela(Tabela* t){
    t->tamanho = rand() % MAX_TAM + 1;
    for(int i = 0; i < t->tamanho; i++){
        t->elemento[i] = rand() % VALOR_MAX;
    }
}

static int esta_ordenada(const Tabela* t){
    for(int i = 1; i < t->tamanho; i++){
        if(t->elemento[i - 1] > t->elemento[i]) return 0;
    }
    return 1;
}

static void imprimir_trecho(const char* titulo, const Tabela* t){
    int limite = t->tamanho < 15 ? t->tamanho : 15;
    printf("%s: ", titulo);
    for(int i = 0; i < limite; i++){
        printf("%d ", t->elemento[i]);
    }
    if(t->tamanho > limite) printf("... (mostrando %d de %d)", limite, t->tamanho);
    printf("\n");
}

/*
 * Mede o tempo médio (em ms) de uma ordenação.
 * Como o vetor é pequeno (até MAX_TAM), uma única execução dura microssegundos
 * e o clock() não tem resolução para isso. Por isso repetimos várias vezes
 * e descontamos o custo de copiar a tabela original a cada repetição.
 * Ao final, 'dest' contém a tabela ordenada.
 */
static double medir_tempo_ms(Ordenador sort, const Tabela* original, Tabela* dest){
    volatile int sink = 0;

    clock_t ini = clock();
    for(int r = 0; r < REPETICOES; r++){
        *dest = *original;
        sort(dest);
    }
    clock_t fim = clock();
    double total = (double)(fim - ini) / CLOCKS_PER_SEC;

    ini = clock();
    for(int r = 0; r < REPETICOES; r++){
        *dest = *original;
        sink += dest->elemento[0];
    }
    fim = clock();
    double copia = (double)(fim - ini) / CLOCKS_PER_SEC;

    /* deixa 'dest' ordenada para a verificação */
    *dest = *original;
    sort(dest);

    double liquido = total - copia;
    if(liquido < 0) liquido = 0;
    (void)sink;
    return liquido / REPETICOES * 1000.0;
}

static double testar(const char* nome, Ordenador sort, const Tabela* original){
    Tabela trabalho;
    double ms = medir_tempo_ms(sort, original, &trabalho);

    printf("\n--- %s ---\n", nome);
    imprimir_trecho("Antes ", original);
    imprimir_trecho("Depois", &trabalho);
    printf("Ordenado corretamente: %s\n", esta_ordenada(&trabalho) ? "SIM" : "NAO");
    printf("Tempo medio (%d execucoes): %.6f ms (%.2f us)\n", REPETICOES, ms, ms * 1000.0);
    return ms;
}

static void menu(void){
    printf("\n===== Teste de algoritmos de ordenacao =====\n");
    for(int i = 0; i < NUM_ALGORITMOS; i++){
        printf("%d - %s\n", i + 1, algoritmos[i].nome);
    }
    printf("%d - Comparar todos\n", NUM_ALGORITMOS + 1);
    printf("%d - Gerar novo conjunto aleatorio\n", NUM_ALGORITMOS + 2);
    printf("0 - Sair\n");
    printf("Opcao: ");
}

int main(void){
    srand((unsigned)time(NULL));

    Tabela original;
    gerar_tabela(&original);
    printf("Conjunto gerado com %d elementos.\n", original.tamanho);

    int opcao;
    do{
        menu();
        if(scanf("%d", &opcao) != 1){
            printf("Entrada invalida.\n");
            while(getchar() != '\n');   /* limpa o buffer */
            opcao = -1;
            continue;
        }

        if(opcao == 0){
            printf("Encerrando.\n");
        } else if(opcao >= 1 && opcao <= NUM_ALGORITMOS){
            const Algoritmo* a = &algoritmos[opcao - 1];
            testar(a->nome, a->funcao, &original);
        } else if(opcao == NUM_ALGORITMOS + 1){
            double tempos[NUM_ALGORITMOS];
            for(int i = 0; i < NUM_ALGORITMOS; i++){
                tempos[i] = testar(algoritmos[i].nome, algoritmos[i].funcao, &original);
            }
            printf("\n===== Resumo (%d elementos) =====\n", original.tamanho);
            for(int i = 0; i < NUM_ALGORITMOS; i++){
                printf("%-16s %10.2f us\n", algoritmos[i].nome, tempos[i] * 1000.0);
            }
        } else if(opcao == NUM_ALGORITMOS + 2){
            gerar_tabela(&original);
            printf("Novo conjunto gerado com %d elementos.\n", original.tamanho);
        } else {
            printf("Opcao invalida.\n");
        }
    } while(opcao != 0);

    return 0;
}