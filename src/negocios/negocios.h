#ifndef NEGOCIOS_H
#define NEGOCIOS_H
#include "../dados/dados.h"

void inicializarDisponibilidade(int matriz[LINHAS][COLUNAS]);

void traduzirMatriz(int indice_turno, int dia);

int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS]);

void bloquearPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia);

void liberarPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia);

int solicitarEmprestimo(brinquedo *b, pai *interessado, pai *doador, proposta *p);

int finalizarSolicitacao(proposta *p, brinquedo *b, pai *interessado, pai *doador);

void inicializarProposta(brinquedo *b, pai *interessado, pai *doador, proposta *p);

void atualizarMatrizBrinquedo(int *matriz_brinquedo[LINHAS][COLUNAS], int *matriz_dono[LINHAS][COLUNAS]);

void inicializarBrinquedo(brinquedo *b, pai *doador);

#endif