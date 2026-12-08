#include <stdio.h>
#include "negocios.h"
#define LINHAS 3
#define COLUNAS 7


int main(){

    int matriz_1[LINHAS][COLUNAS];
    int matriz_2[LINHAS][COLUNAS];


    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            matriz_1[i][j] = 1;
        }
    }
    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            matriz_2[i][j] = 1;
        }
    }

    printf("antes da inicializacao:\n");

    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            printf("%d", matriz_1[i][j]);
        }
        printf("\n");
    }

    inicializarDisponibilidade(matriz_1);
    inicializarDisponibilidade(matriz_2);


    printf("\ndepois da inicializacao:\n");
    
    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            printf("%d", matriz_1[i][j]);
        }
        printf("\n");
    }

    liberarPeriodo(matriz_1, 2, 5);
    
    printf("\ndepois da liberacao:\n");
    
    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            printf("%d", matriz_1[i][j]);
        }
        printf("\n");
    }

    bloquearPeriodo(matriz_1, 2, 5);

    printf("\ndepois do bloqueio:\n");
    
    for (int i = 0; i<LINHAS; i++){
        for (int j = 0; j< COLUNAS; j++){
            printf("%d", matriz_1[i][j]);
        }
        printf("\n");
    }

    liberarPeriodo(matriz_1, 1, 3);
    liberarPeriodo(matriz_2, 1, 1);
    
    verificarDisponibilidade(matriz_1, matriz_2);

}