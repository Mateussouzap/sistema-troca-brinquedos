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

    
    // pais
    pai doador = {
    .id_pai = 1,
    .matriz_pai = {
        {0, 1, 1, 0, 1, 0, 0},
        {0, 1, 0, 1, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0}
        }
    } ;

    pai interessado = {
        .id_pai = 2,
        .matriz_pai = {
            {0, 1, 0, 0, 1, 0, 0},
            {0, 0, 1, 1, 1, 0, 0},
            {0, 0, 0, 0, 0, 0, 0}
        }
    };

    pai interessado2 = {
        .id_pai = 3,
        .matriz_pai = {
            {0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0},
            {1, 1, 1, 1, 1, 1, 1}
        }
    };

    //brinquedo
    brinquedo b1 = {
    .id_brinquedo = 1,
    .id_pai_dono = 1,
    .situacao = disponivel,
    .matriz_disponibilidade_b = {
        {0, 1, 1, 0, 1, 0, 0},
        {0, 1, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0}
        }
    };

    brinquedo b2 = {
        .id_brinquedo = 2,
        .id_pai_dono = 1,
        .situacao = negociacao,
        .matriz_disponibilidade_b = {
            {1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1}
        }
    };

    brinquedo b3 = {
        .id_brinquedo = 3,
        .id_pai_dono = 3,
        .situacao = disponivel,
        .matriz_disponibilidade_b = {
            {1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1},
            {1, 1, 1, 1, 1, 1, 1}
        }
    };

    //propostas
    proposta p1 = {0};
    proposta p2 = {0};
    proposta p3 = {0};

    int matriz_resultado[3][7] = {0};
    int resultado;

    solicitarEmprestimo(&b1, &p1, &p2, &p1);

}