#include <stdio.h>
#include <string.h>
#include "negocios.h"

#define LINHAS 3
#define COLUNAS 7


void traduzirMatriz(int turno, int dia){

    switch (turno)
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

void inicializarProposta(brinquedo *b, pai *interessado, pai *doador, proposta *p){

    p->id_brinquedo = b->id_brinquedo;
    p->id_pai_interessado = interessado->id_pai;
    p->id_pai_doador = doador->id_pai;
    p->situacao = rascunho;
    p->devolucao_data[0] = '\0';
    p->retirada_data[0] = '\0';
    p->devolucao_endereco[0] = '\0';
    p->retirada_endereco[0] = '\0';
    p->turno_devolucao = indefinido;
    p->turno_retirada = indefinido;
    p->id_proposta = -1;

}


int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS]){
    
    int contador=0;
    printf("\nPeriodos disponiveis:");

    for (int i=0; i < LINHAS; i++){
        for (int j = 0; j < COLUNAS; j++){
            if (matriz[i][j] == 1 && matriz_2[i][j] == 1){
                printf("\n");
                traduzirMatriz(i, j);
                contador++;
            }
        }
    }
    if (contador==0){
        printf("\nNao ha periodos compativeis.");
        return 1;
        ;
    }
    return 0;
}

void bloquearPeriodo(int matriz[LINHAS][COLUNAS], int turno, int dia){

    if (turno < 0 || turno > 2 || dia < 0 || dia > 6) {
        printf("Turno ou dia inválido.\n");
        return;
    }
    else if (matriz[turno][dia] == 0) {
        printf("Período já está bloqueado.\n");
        return;
    } else {
        matriz[turno][dia] = 0;
    }

}

void liberarPeriodo(int matriz[LINHAS][COLUNAS], int turno, int dia){

    if (turno < 0 || turno > 2 || dia < 0 || dia > 6) {
        printf("Turno ou dia inválido.\n");
        return;
        }
    else if (matriz[turno][dia] == 1) {
        printf("Período já está disponível.\n");
        return;
    } else {
        matriz[turno][dia] = 1;
    }

}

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
    } else {

        inicializarProposta(b, interessado, doador, p);
        inicializarDisponibilidade(tmp_matriz);

        memcpy(tmp_matriz, b->matriz_disponibilidade_b, sizeof(b->matriz_disponibilidade_b));
        
        verificarDisponibilidade(b->matriz_disponibilidade_b, interessado->matriz_pai);
        
        if (verificarDisponibilidade(b->matriz_disponibilidade_b, interessado->matriz_pai)==1) {
            return 7; // Erro: Nenhum horário compatível encontrado.
        } 
        
        
    }

    finalizarSolicitacao(p, b, interessado, doador);

    return 0;

} 

int finalizarSolicitacao(proposta *p, brinquedo *b, pai *interessado, pai *doador){
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 1; //Erro: Brinquedo inválido ou não corresponde à proposta.
    } else if (interessado == NULL || interessado->id_pai != p->id_pai_interessado) {
        return 2; //Erro: Pai interessado inválido ou não corresponde à proposta.
    } else if (doador == NULL || doador->id_pai != p->id_pai_doador) {
        return 3; //Erro: Pai doador inválido ou não corresponde à proposta.
    } else if (b->id_pai_dono == interessado->id_pai) {
        return 6; //Erro: Incapaz de solicitar o próprio brinquedo.
    } else if (p == NULL) {
        return 7; //Erro: ID da proposta inváldo.
    } else if (p->situacao == rascunho){
        p->situacao = pendente;
        return 0;
    } else if (b->situacao == disponivel) {
        b->situacao = negociacao;   
        return 0;
    }  else {
        return 0; //Sucesso: Solicitação finalizada com sucesso.
    }
}