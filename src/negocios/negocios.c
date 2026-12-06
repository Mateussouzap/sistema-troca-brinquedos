#include <stdio.h>
#include "negocios.h"

// traduçao de matriz
void traduzirMatriz(int indice_turno, int dia){

    switch (indice_turno)
    {
    case 0:
        printf("Manhã, ");
        break;
    case 1:
        printf("Tarde, ");
        break;
    case 2:
        printf("Noite, ");
        break;
    
    default:
        break;
    }

    switch (dia)
    {
    case 0:
        printf("Domingo\n");
        break;
    case 1:
        printf("Segunda\n");
        break;  
    case 2:
        printf("Terça\n");
        break;
    case 3:
        printf("Quarta\n");
        break;
    case 4:
        printf("Quinta\n");
        break;
    case 5:
        printf("Sexta\n");
        break;
    case 6:
        printf("Sábado\n");
        break;
    default:
        break;
    }

}

//1.inicializar matriz de disponibilidade
void inicializarDisponibilidade(int matriz[LINHAS][COLUNAS]){


    /*obs: matriz[i = turno][j = dia]
    1 = disponível
    0 = indispoível*/

    for (int i = 0; i < LINHAS; i++){
        for (int j = 0; j <COLUNAS; j++){
            matriz[i][j] = 0;
        }
    }

}

//4. verifica e sugere horarios compativeis para ambos os pais
int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS], int matriz_resultado[LINHAS][COLUNAS]){
    int compativeis = 0;

    inicializarDisponibilidade(matriz_resultado);

    for (int i=0; i < LINHAS; i++){
        for (int j = 0; j < COLUNAS; j++){
            if (matriz[i][j] == 1 && matriz_2[i][j] == 1){
                matriz_resultado[i][j] = matriz[i][j];
                traduzirMatriz(i, j);
                compativeis++;
                //printf( "Dia: %d, Turno: %d", j, i);
            }
        }
    }

    return compativeis; 
}

//2. bloquear periodo
void bloquearPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia){

    if (indice_turno < 0 || indice_turno > 2 || dia < 0 || dia > 6) {
        printf("Turno ou dia inválido.\n");
        return;
    }
    else if (matriz[indice_turno][dia] == 0) {
        printf("Período já está bloqueado.\n");
        return;
    } else {
        matriz[indice_turno][dia] = 0;
    }

}

//3. liberar período
void liberarPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia){

    if (indice_turno < 0 || indice_turno > 2 || dia < 0 || dia > 6) {
        printf("Turno ou dia inválido.\n");
        return;
        }
    else if (matriz[indice_turno][dia] == 1) {
        printf("Período já está disponível.\n");
        return;
    } else {
        matriz[indice_turno][dia] = 1;
    }

}

int matriz_brinquedo[LINHAS][COLUNAS];

// propondo proposta
// declarar proposta na teste main
int solicitarEmprestimo(brinquedo *b, pai *interessado, pai *doador, proposta *p){

    int tmp_matriz[LINHAS][COLUNAS];

    if (b == NULL) {
        return 1; // Erro: Brinquedo inválido.
    } else if (interessado == NULL) {
        return 2; // Erro: Pai interessado inválido.
    } else if (doador == NULL) {
        return 3; // Erro: Pai doador inválido.
    } else if (doador->id_pai != b->id_pai_dono) {
        return 4; // Erro: ID_Pai doador desconhecido.
    } else if (b->situacao != disponivel) {
        return 5; // Erro: Brinquedo indisponível.
    } else if (b->id_pai_dono == interessado->id_pai) {
        return 6; // Erro: Incapaz de solicitar o próprio brinquedo.
    }
    
    int compativeis = verificarDisponibilidade(b->matriz_brinquedo, interessado->matriz_pai, tmp_matriz);

    if (compativeis == 0) {
        return 7; // Erro: Nenhum horario compativel encontrado.
    }

    p->id_brinquedo = b->id_brinquedo;
    p->id_pai_interessado = interessado->id_pai;
    p->id_pai_doador = doador->id_pai;
    p->situacao = rascunho; 

    return 0; // Sucesso: Solicitacao de emprestimo valida.
}

// funcao para finalizar e enviar as infos pros arquivos
int finalizarSolicitacao(proposta *p, brinquedo *b, pai *interessado, pai *doador) {
    if (p == NULL) {
        return 7; // Erro: Proposta invalida.
    }
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 1; // Erro: Brinquedo invalido ou nao corresponde a proposta.
    }
    if (interessado == NULL || interessado->id_pai != p->id_pai_interessado) {
        return 2; // Erro: Pai interessado invalido ou nao corresponde a proposta.
    }
    if (doador == NULL || doador->id_pai != p->id_pai_doador) {
        return 3; // Erro: Pai doador invalido ou nao corresponde a proposta.
    }
    if (b->id_pai_dono == interessado->id_pai) {
        return 6; // Erro: Incapaz de solicitar o proprio brinquedo.
    }
    if (p->situacao != rascunho) {
        return 4; // Erro: Proposta nao esta em rascunho.
    }
    if (b->situacao != disponivel) {
        return 5; // Erro: Brinquedo nao esta disponivel.
    }

    p->situacao = pendente;
    b->situacao = negociacao;

    return 0; // Sucesso: Solicitacao finalizada com sucesso.
}