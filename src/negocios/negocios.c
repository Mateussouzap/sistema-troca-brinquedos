#include <stdio.h>
#include <string.h>
#include <time.h>
#include "negocios.h"

#define LINHAS 3
#define COLUNAS 7

int validarVetor(const void *vetor, int quantidade){

    if (quantidade < 0){
        return 1;
    } else if (vetor == NULL && quantidade > 0){
        return 1;
    }

    return 0;

}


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

void inicializarDisponibilidade(int matriz[LINHAS][COLUNAS], int valor){


    /*obs: matriz[i = turno][j = dia]
    1 = disponível
    0 = indispoível*/
    for (int i = 0; i < LINHAS; i++){
        for (int j = 0; j <COLUNAS; j++){
            matriz[i][j] = valor;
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
    p->id_ultimo_remetente = interessado->id_pai;

}

void inicializarBrinquedo(brinquedo *b, pai *doador){

    b->id_pai_dono = doador->id_pai;
    b->id_brinquedo = -1;
    b->nome[0] = '\0';
    b->link_fotos[0] = '\0';
    b->condicao[0] = '\0';
    b->descricao[0] = '\0';
    b->situacao = disponivel;
    inicializarDisponibilidade(b->matriz_disponibilidade_b, 1); 

}

void inicializarEmprestimo(emprestimo *e, const proposta *p, const char *data_inicio){

    e->id_emprestimo = -1;
    e->id_proposta = p->id_proposta;
    e->id_brinquedo = p->id_brinquedo;
    e->id_pai_dono = p->id_pai_doador;
    e->id_pai_interessado = p->id_pai_interessado;
    snprintf(e->data_devolucao_prevista,  sizeof(e->data_devolucao_prevista), "%s", p->devolucao_data);
    snprintf(e->data_inicio, sizeof(e->data_inicio), "%s",  data_inicio);
    e->data_devolucao_real[0] = '\0';
    e->dias_atraso = 0;
    e->valor_cobranca = 0;
    e->situacao = ativo;

    
}

void inicializarHistorico(historico *h, const char *data, const char *tipo_evento, 
    const char *descricao){

    h->id_registro = -1;
    snprintf(h->data, sizeof(h->data), "%s", data);
    snprintf(h->tipo_evento, sizeof(h->tipo_evento), "%s", tipo_evento);
    snprintf(h->descricao, sizeof(h->descricao), "%s", descricao);


}


int obterDiaSemana(const char *data) {
    
    int ano, mes, dia;
    struct tm calendario = {0};

    if (data == NULL || strlen(data) != 10) {
        return -1;
    }

    if (sscanf(data, "%d-%d-%d", &ano, &mes, &dia) != 3) {
        return -1;
    }
    calendario.tm_year = ano - 1900;
    calendario.tm_mon = mes - 1;
    calendario.tm_mday = dia;

    if (mktime(&calendario) == (time_t)-1) {
        return -1;
    }

    if (calendario.tm_mday != dia ||
        calendario.tm_mon != mes - 1 ||
        calendario.tm_year != ano - 1900) {
        return -1;
    }
    
    return calendario.tm_wday;
}



int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS],
                            int matriz_3[LINHAS][COLUNAS]){
    
    int contador=0;


    printf("\nPeriodos disponiveis:");

    for (int i=0; i < LINHAS; i++){
        for (int j = 0; j < COLUNAS; j++){
            if (matriz[i][j] == 1 && matriz_2[i][j] == 1 && matriz_3[i][j]){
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
    } else if (matriz[turno][dia] == 0) {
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

        } else if (matriz[turno][dia] == 1) {
        printf("Período já está disponível.\n");
        return;

    } else {
        matriz[turno][dia] = 1;
    }

}

int solicitarEmprestimo(brinquedo *b, pai *interessado, pai *doador, proposta *p){


    if (p == NULL) {
        return -1; // Erro: Proposta inválida.
    } else 
    if (b == NULL) {
        return 1; // Erro: Brinquedo inválido.
    } else 
    if (interessado == NULL) {
        return 2; // Erro: Pai interessado inválido.
    } else 
    if (doador == NULL) {
        return 3; // Erro: Pai doador inválido.
    } else 
    if (doador->id_pai != b->id_pai_dono) {
        return 4; // Erro: ID_Pai doador desconhecido.
    } else 
    if (b->id_pai_dono == interessado->id_pai) {
        return 5; // Erro: Incapaz de solicitar o próprio brinquedo.
    } 
    
    inicializarProposta(b, interessado, doador, p);

    return 0;

} 

int finalizarSolicitacao(proposta *p, brinquedo *b, pai *interessado, pai *doador){
    
    if (p==NULL) {
        return 1; // Erro: Proposta inválida.
    } else 
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 2; //Erro: Brinquedo inválido ou não corresponde à proposta.
    } else 
    if (p->situacao != rascunho){
        return 3; //Erro: Situação da proposta inviável.
    }else 
    if (interessado == NULL || interessado->id_pai != p->id_pai_interessado) {
        return 4; //Erro: Pai interessado inválido ou não corresponde à proposta.
    } else 
    if (doador == NULL || doador->id_pai != p->id_pai_doador) {
        return 5; //Erro: Pai doador inválido ou não corresponde à proposta.
    } else 
    if (doador->id_pai != b->id_pai_dono) {
        return 6; // Erro: ID_Pai doador desconhecido.
    } else 
    if (b->id_pai_dono == interessado->id_pai) {
        return 7; //Erro: Incapaz de solicitar o próprio brinquedo.
    } else 
    if (p->devolucao_data[0] == '\0' || p->devolucao_endereco[0]  == '\0'
              || p->retirada_data[0]  == '\0' || p->retirada_endereco[0]  == '\0'
              || obterDiaSemana(p->devolucao_data)== -1 || obterDiaSemana(p->retirada_data)== -1){
        return 8; //Erro: Data ou endereço de encontros estão indefinidos.
    } else 
    if ((strcmp(p->retirada_data, p->devolucao_data) > 0)
              ||((strcmp(p->retirada_data, p->devolucao_data) == 0) 
              &&(p->turno_retirada >= p->turno_devolucao)) ) {
        return 9; //Erro: Data de devolução antes da data de retirada.
    } else 
    if (p->turno_devolucao == indefinido || p->turno_retirada == indefinido) {
        return 10; //Erro: Turnos e de encontros estão indefinidos.
    } else 
    if (b->situacao == disponivel){
        b->situacao = negociacao;
    }



    p->situacao = pendente;

    return 0; //Sucesso: Solicitação finalizada com sucesso.
}

int aceitarProposta(proposta *p, brinquedo *b, pai *doador, pai *interessado,
    const proposta *vetor_p, int quantidade_p, const emprestimo *vetor_e, int quantidade_e, 
    int id_remetente){
    
    if (validarVetor(vetor_p, quantidade_p) == 1) {
        return -1;
    }
    if (validarVetor(vetor_e, quantidade_e) == 1){
        return -1;
    }

    
    if (p==NULL) {
        return 1; // Erro: Proposta inválida.
    } else 
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 2; //Erro: Brinquedo inválido ou não corresponde à proposta.
    } else 
    if (p->situacao != pendente){
        return 3; //Erro: Situação da proposta inviável.
    }else 
    if (interessado == NULL || interessado->id_pai != p->id_pai_interessado) {
        return 4; //Erro: Pai interessado inválido ou não corresponde à proposta.
    } else 
    if (doador == NULL || doador->id_pai != p->id_pai_doador) {
        return 5; //Erro: Pai doador inválido ou não corresponde à proposta.
    } else
    if (doador->id_pai != b->id_pai_dono) {
        return 6; // Erro: ID_Pai doador desconhecido.
    } else 
    if (verificarConflitoReserva(p, vetor_p, quantidade_p, vetor_e, quantidade_e) == 1) {
        return 7; // Erro: Conflito entre reservas.
    }

    if ((id_remetente != p->id_pai_doador &&
        id_remetente != p->id_pai_interessado) ||
        id_remetente == p->id_ultimo_remetente) {
        return 8; 

    }

    p->situacao = aceita;

    if (b->situacao != emprestado) {
        b->situacao = reservado; 
    }



    return 0;

}

int recusarProposta(proposta *p, brinquedo *b, pai *doador, pai *interessado, 
    const proposta *vetor, int quantidade, int id_remetente){

    int propostas_pendentes = 0;

    if (validarVetor(vetor, quantidade) == 1) {
        return -1;
    }

    if (p==NULL) {
        return 1; // Erro: Proposta inválida.
    } else
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 2; //Erro: Brinquedo inválido ou não corresponde à proposta.
    } else
    if (p->situacao != pendente){
        return 3; //Erro: Situação do brinquedo ou da proposta inviáveis.
    }else 
    if (interessado == NULL || interessado->id_pai != p->id_pai_interessado) {
        return 4; //Erro: Pai interessado inválido ou não corresponde à proposta.
    } else 
    if (doador == NULL || doador->id_pai != p->id_pai_doador) {
        return 5; //Erro: Pai doador inválido ou não corresponde à proposta.
    } else 
    if (doador->id_pai != b->id_pai_dono) {
        return 6; // Erro: ID_Pai doador desconhecido.
    } 

    if ((id_remetente != p->id_pai_doador && 
        id_remetente != p->id_pai_interessado) ||
        id_remetente == p->id_ultimo_remetente) {
        return 8;
    }

    p->situacao = recusada;

    if (b->situacao == negociacao) {
        for (int i = 0; i < quantidade; i++) {
            if (vetor[i].situacao == pendente && vetor[i].id_brinquedo == p->id_brinquedo){
                propostas_pendentes++;
            }
        }
        if (propostas_pendentes == 0){
            b->situacao = disponivel;
        } 
    }

    
    return 0;
    
}

int compararPeriodos(const char *data1, turno turno1, const char *data2, turno turno2) {

    int comparacao = strcmp(data1, data2);

    if (comparacao != 0) {
        return comparacao;
    }

    return turno1 - turno2;
}

int reservaEncerrada(int id_proposta, const emprestimo *vetor, int quantidade) {

    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_proposta == id_proposta && vetor[i].situacao == devolvido) {
            return 1;
        }
    }

    return 0;
}
int verificarConflitoReserva(const proposta *p, const proposta *vetor, int quantidade,
    const emprestimo *emprestimos, int qtd_emprestimos) {

    for (int i = 0; i < quantidade; i++) {

        if (vetor[i].id_brinquedo != p->id_brinquedo || vetor[i].situacao != aceita) {
            continue;
        }

        if (reservaEncerrada(vetor[i].id_proposta, emprestimos, qtd_emprestimos))  {
            continue;
        }

        if (compararPeriodos(p->retirada_data, p->turno_retirada,
            vetor[i].devolucao_data, vetor[i].turno_devolucao) <= 0
            && compararPeriodos(p->devolucao_data, p->turno_devolucao,
            vetor[i].retirada_data, vetor[i].turno_retirada) >= 0){
            return 1;
        }

    }

    return 0;
}

int contraproposta(proposta *p, proposta nova, brinquedo *b, pai *interessado, pai *doador, 
    int id_remetente){


    if (p == NULL || p->situacao != pendente) {
        return 1; // proposta inválida ou não pendente
    }

    if (id_remetente != p->id_pai_doador && id_remetente != p->id_pai_interessado) {
        return 2; // remetente não participa da negociação
    }

    if (id_remetente == p->id_ultimo_remetente) {
        return 3; // remetente precisa aguardar a resposta do outro pai
    }

    nova.id_proposta = p->id_proposta;
    nova.id_brinquedo = p->id_brinquedo;
    nova.id_pai_interessado = p->id_pai_interessado;
    nova.id_pai_doador = p->id_pai_doador;

    nova.situacao = rascunho;
    nova.id_ultimo_remetente = id_remetente;

    if (finalizarSolicitacao(&nova, b, interessado, doador) != 0) {
        return 4; // novas condições inválidas
    }

    *p = nova;

    return 0; //contraproposta enviada


}

int efetivarEmprestimo(emprestimo *e, const proposta *p, brinquedo *b, const emprestimo *vetor, 
    int quantidade, const char *data_inicio, int id_remetente){
    
    if (validarVetor(vetor, quantidade) == 1) {
        return -1;
    }


    if (e==NULL){
        return 1; // Erro: Empréstimo inválido.
    }else 
    if (p==NULL || p->situacao != aceita) {
        return 2; // Erro: Proposta inválida.
    } else
    if (b == NULL || b->id_brinquedo != p->id_brinquedo) {
        return 3; //Erro: Brinquedo inválido ou não corresponde à proposta.
    } else 
    if (b->situacao==emprestado){
        return 4; // Erro: Brinquedo emprestado.
    } else 
    if (b->id_pai_dono!=p->id_pai_doador){
        return 5; // Erro: Dono do brinquedo diferente do pai doador na proposta.
    } else
    if (obterDiaSemana(data_inicio) == -1){
        return 6; // Erro: Data inválida.
    } else 
    if (id_remetente != b->id_pai_dono){
        return 7; // Erro: Apenas o dono pode confirmar a entrega. 
    } else 
    if (strcmp(data_inicio, p->retirada_data) < 0 || strcmp(data_inicio, p->devolucao_data) > 0){
        return 9; // Erro: Data de retirada real diferede da marcada.
    }


    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_proposta == p->id_proposta){
            return 8; // Erro: Proposta já originou outro empréstimo.
        }
    }




    b->situacao = emprestado;
    inicializarEmprestimo(e, p, data_inicio);

    return 0;
}

int finalizaEmprestimo(emprestimo *e, brinquedo *b, int id_remetente, const char *data_devolucao,
    const proposta *vetor_p, int quantidade_p, const emprestimo *vetor_e, int quantidade_e){

    int dias_atraso;

    if (validarVetor(vetor_p, quantidade_p) == 1) {
        return -1;
    }
    if (validarVetor(vetor_e, quantidade_e) == 1){
        return -1;
    }

    if (e==NULL || e->situacao != ativo){
        return 1; // Erro: Empréstimo inválido.
    } else
    if (b == NULL || b->id_brinquedo != e->id_brinquedo) {
        return 2; //Erro: Brinquedo inválido ou não corresponde ao empréstimo.
    } else 
    if (b->situacao!=emprestado){
        return 3; // Erro: Brinquedo não está emprestado.
    } else 
    if (b->id_pai_dono !=e ->id_pai_dono){
        return 4; // Erro: Dono do brinquedo diferente do pai doador no empréstimo.
    } else 
    if (id_remetente != b->id_pai_dono){
        return 5; // Erro: Apenas o dono pode confirmar a devolução.
    } else 
    if (obterDiaSemana(data_devolucao) == -1){
        return 6; // Erro: Data inválida.
    } else
    if (strcmp(data_devolucao, e->data_inicio) < 0){
        return 9; // Erro: Data de devolução real anterior à de retirada.
    }



    dias_atraso = calcularDiasAtraso(e->data_devolucao_prevista, data_devolucao);
    if (dias_atraso == -1) {
        return -1;
    } else {
        e->valor_cobranca = calcularCobranca(dias_atraso);
    }

    snprintf(e->data_devolucao_real, sizeof(e->data_devolucao_real), "%s", data_devolucao);
    e->dias_atraso = dias_atraso;
    e->situacao = devolvido;
    atualizarSituacaoBrinquedo(b, vetor_p, quantidade_p, vetor_e, quantidade_e);



    return 0;
}

void atualizarSituacaoBrinquedo(brinquedo *b, const proposta *vetor_p, int quantidade_p, 
    const emprestimo *vetor_e, int quantidade_e){


    for (int i = 0; i < quantidade_e; i++) {

        if (vetor_e[i].id_brinquedo == b->id_brinquedo && vetor_e[i].situacao == ativo){
            
            b->situacao = emprestado;
            return;
    
        }
    }

    for (int i = 0; i < quantidade_p; i++) {

        if (vetor_p[i].id_brinquedo == b->id_brinquedo && vetor_p[i].situacao == aceita && 
            reservaEncerrada(vetor_p[i].id_proposta, vetor_e, quantidade_e) == 0) {

            b->situacao = reservado;
            return;

        } 

    }

    for (int i = 0; i < quantidade_p; i++) {

        if (vetor_p[i].id_brinquedo == b->id_brinquedo && vetor_p[i].situacao == pendente) {

            b->situacao = negociacao;
            return;

        }
    }

    b->situacao = disponivel;

}

int calcularDiasAtraso(const char *data_prevista, const char *data_real) {

    if (obterDiaSemana(data_prevista) == -1 ||
        obterDiaSemana(data_real) == -1) {
        return -1; 
    }

    if (strcmp(data_real, data_prevista) <= 0) {
        return 0;
    }

    struct tm prevista = {0};
    struct tm real = {0};

    sscanf(data_prevista, "%d-%d-%d",
           &prevista.tm_year, &prevista.tm_mon, &prevista.tm_mday);

    sscanf(data_real, "%d-%d-%d",
           &real.tm_year, &real.tm_mon, &real.tm_mday);

    prevista.tm_year -= 1900;
    prevista.tm_mon -= 1;

    real.tm_year -= 1900;
    real.tm_mon -= 1;

    time_t tempo_previsto = mktime(&prevista);
    time_t tempo_real = mktime(&real);

    if (tempo_previsto == (time_t)-1 ||
        tempo_real == (time_t)-1) {
        return -1;
    }

    return (int)(difftime(tempo_real, tempo_previsto) / 86400);
}

float calcularCobranca(int quantidade_dias) {
    
    const float valor_multa = 5.0f;

    if (quantidade_dias >= 0){
        return quantidade_dias*valor_multa;
    } else {
        return -1;
    }

}


