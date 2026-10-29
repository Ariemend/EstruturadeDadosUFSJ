#if !defined(PS_H)
#define PS_H
#define MAXTAM 1000

typedef struct Dicionario{
    int chave;
    int informacao;
}dict;

typedef struct Tabela{
    dict item[MAXTAM + 1];
    int tam;
}tabela;

tabela* CriaTabela();
void InsereTabela(tabela* tab, dict registro);
int PesquisaSequencial(tabela* tab, int chave);
int PesquisaSentinela(tabela* tab, int chave);
void LiberaTabela(tabela* tab);
int PesquisaBinaria (tabela* tab, int chave);

#endif // PS
