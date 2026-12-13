#ifndef NEGOCIOS_H
#define NEGOCIOS_H
#include "../dados/dados.h"

void inicializarDisponibilidade(int matriz[LINHAS][COLUNAS], int valor);

void traduzirMatriz(int indice_turno, int dia);

int obterDiaSemana(const char *data);

int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS], int matriz_3[LINHAS][COLUNAS]);

void bloquearPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia);

void liberarPeriodo(int matriz[LINHAS][COLUNAS], int indice_turno, int dia);

int solicitarEmprestimo(brinquedo *b, pai *interessado, pai *doador, proposta *p);

int finalizarSolicitacao(proposta *p, brinquedo *b, pai *interessado, pai *doador);

void inicializarProposta(brinquedo *b, pai *interessado, pai *doador, proposta *p);

void inicializarBrinquedo(brinquedo *b, pai *doador);

int aceitarProposta(proposta *p, brinquedo *b, pai *doador, pai *interessado, const proposta *vetor, int quantidade, const emprestimo *emprestimos, int qtd_emprestimos, int id_remetente);

int recusarProposta(proposta *p, brinquedo *b, pai *doador, pai *interessado, const proposta *vetor, int quantidade, int id_remetente);

int reservaEncerrada(int id_proposta, const emprestimo *vetor, int quantidade);

int compararPeriodos(const char *data1, turno turno1, const char *data2, turno turno2);

int verificarConflitoReserva(const proposta *p, const proposta *vetor, int quantidade, const emprestimo *emprestimos, int qtd_emprestimos);

int contraproposta(proposta *p, proposta nova, brinquedo *b, pai *interessado, pai *doador, int id_remetente);

void inicializarEmprestimo(emprestimo *e, const proposta *p, const char *data_inicio);

int efetivarEmprestimo(emprestimo *e, const proposta *p, brinquedo *b, const emprestimo *vetor, int quantidade, const char *data_inicio, int id_remetente);

int finalizaEmprestimo(emprestimo *e, brinquedo *b, int id_remetente, const char *data_devolucao, const proposta *vetor_p, int quantidade_p, const emprestimo *vetor_e, int quantidade_e);

void atualizarSituacaoBrinquedo(brinquedo *b, const proposta *vetor_p, int quantidade_p, const emprestimo *vetor_e, int quantidade_e);

int calcularDiasAtraso(const char *data_prevista, const char *data_real);

float calcularCobranca(int quantidade_dias);

void inicializarHistorico(historico *h, const char *data, const char *tipo_evento, const char *descricao);

int validarVetor(const void *vetor, int quantidade);

#endif