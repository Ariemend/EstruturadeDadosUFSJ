#include <stdio.h>
#include "Fila.h"

int main(){
    Fila fila = CriarFila();
    if(FilaVazia(fila) == 1){
        printf("Fila Vazia");
    }
    return 0;
}