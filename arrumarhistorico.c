#include <stdio.h>
#include <string.h>
#include "dados/dados.h"
int main(void) {
    int capPais = 2, qtdPais = 0;
    int capBrinq = 2, qtdBrinq = 0;
    int capProp = 2, qtdProp = 0;
    int capEmp = 2, qtdEmp = 0;
    int capHist = 2, qtdHist = 0;

    pai *pais = alocarVetorPais(capPais);
    brinquedo *brinquedos = alocarVetorBrinquedos(capBrinq);
    proposta *propostas = alocarVetorPropostas(capProp);
    emprestimo *emprestimos = alocarVetorEmprestimos(capEmp);
    historico *logs = alocarVetorHistorico(capHist);

    if (!pais || !brinquedos || !propostas || !emprestimos || !logs) {
        printf("Erro ao alocar memoria inicial.\n");
        return 1;
    }

    int stPais = carregarPais(&pais, &qtdPais, &capPais, ARQ_PAIS);
    int stBrinq = carregarBrinquedos(&brinquedos, &qtdBrinq, &capBrinq, ARQ_BRINQUEDOS);
    int stProp = carregarPropostas(&propostas, &qtdProp, &capProp, ARQ_PROPOSTAS);
    int stEmp = carregarEmprestimos(&emprestimos, &qtdEmp, &capEmp, ARQ_EMPRESTIMOS);
    int stHist = carregarHistorico(&logs, &qtdHist, &capHist, ARQ_HISTORICO);

    printf("Status carregamento -> Pais:%d | Brinq:%d | Prop:%d | Emp:%d | Hist:%d\n",
           stPais, stBrinq, stProp, stEmp, stHist);

    if (stPais == 0 && stBrinq == 0) {
        pai p1, p2;
        memset(&p1, 0, sizeof(pai));
        p1.id_pai = 1;
        strcpy(p1.nome, "Carlos Eduardo");
        strcpy(p1.telefone, "(98) 98888-1111");
        p1.matriz_pai[0][1] = 1; 

        memset(&p2, 0, sizeof(pai));
        p2.id_pai = 2;
        strcpy(p2.nome, "Fernanda Lima");
        strcpy(p2.telefone, "(98) 99999-2222");
        p2.matriz_pai[1][3] = 1;
        p2.matriz_pai[2][5] = 1;

        cadastrarPai(&pais, &qtdPais, &capPais, p1);
        cadastrarPai(&pais, &qtdPais, &capPais, p2);

        brinquedo b1, b2;
        memset(&b1, 0, sizeof(brinquedo));
        b1.id_brinquedo = 101;
        b1.id_pai_dono = 1;
        strcpy(b1.nome, "Pista Hot Wheels");
        strcpy(b1.link_fotos, "https://exemplo.com/pista.jpg");
        strcpy(b1.condicao, "Seminovo");
        strcpy(b1.descricao, "Pista completa com 2 carrinhos.");
        b1.situacao = emprestado;
        b1.matriz_disponibilidade_b[1][3] = 1;

        memset(&b2, 0, sizeof(brinquedo));
        b2.id_brinquedo = 102;
        b2.id_pai_dono = 2;
        strcpy(b2.nome, "Lego Castelo Medieval");
        strcpy(b2.link_fotos, "https://exemplo.com/lego.jpg");
        strcpy(b2.condicao, "Otimo estado");
        strcpy(b2.descricao, "Caixa original com manual e 350 pecas.");
        b2.situacao = disponivel;
        b2.matriz_disponibilidade_b[2][5] = 1;

        cadastrarBrinquedo(&brinquedos, &qtdBrinq, &capBrinq, b1);
        cadastrarBrinquedo(&brinquedos, &qtdBrinq, &capBrinq, b2);

        proposta pr1;
        memset(&pr1, 0, sizeof(proposta));
        pr1.id_proposta = 201;
        pr1.id_brinquedo = 101;
        pr1.id_pai_interessado = 2;
        pr1.id_pai_doador = 1;
        strcpy(pr1.retirada_data, "10-12-2026");
        pr1.turno_retirada = tarde;
        pr1.turno_devolucao = tarde;
        strcpy(pr1.devolucao_data, "17-12-2026");
        strcpy(pr1.retirada_endereco, "Praca da Lagoa, Sao Luis");
        strcpy(pr1.devolucao_endereco, "Praca da Lagoa, Sao Luis");
        pr1.situacao = aceita;
        pr1.id_proposta = 0;

        cadastrarProposta(&propostas, &qtdProp, &capProp, pr1);

        emprestimo emp1;
        memset(&emp1, 0, sizeof(emprestimo));
        emp1.id_emprestimo = 301;
        emp1.id_proposta = 201;
        emp1.id_brinquedo = 101;
        emp1.id_pai_dono = 1;
        emp1.id_pai_interessado = 2;
        strcpy(emp1.data_inicio, "10-12-2026");
        strcpy(emp1.data_devolucao_prevista, "17-12-2026");
        strcpy(emp1.data_devolucao_real, "");
        emp1.dias_atraso = 0;
        emp1.valor_cobranca = 0.0f;
        emp1.situacao = ativo;

        cadastrarEmprestimo(&emprestimos, &qtdEmp, &capEmp, emp1);

        historico h1, h2;
        memset(&h1, 0, sizeof(historico));
        h1.id_registro = 1;
        strcpy(h1.data, "2026-12-08");
        strcpy(h1.tipo_evento, "Cadastro");
        strcpy(h1.descricao, "Brinquedo Pista Hot Wheels cadastrado por Carlos Eduardo.");

        memset(&h2, 0, sizeof(historico));
        h2.id_registro = 2;
        strcpy(h2.data, "2026-12-10");
        strcpy(h2.tipo_evento, "Emprestimo");
        strcpy(h2.descricao, "Emprestimo 301 iniciado para Fernanda Lima.");

        registrarHistorico(&logs, &qtdHist, &capHist, h1);
        registrarHistorico(&logs, &qtdHist, &capHist, h2);

        int ok1 = salvarPais(pais, qtdPais, ARQ_PAIS);
        int ok2 = salvarBrinquedos(brinquedos, qtdBrinq, ARQ_BRINQUEDOS);
        int ok3 = salvarPropostas(propostas, qtdProp, ARQ_PROPOSTAS);
        int ok4 = salvarEmprestimos(emprestimos, qtdEmp, ARQ_EMPRESTIMOS);
        int ok5 = salvarHistorico(logs, qtdHist, ARQ_HISTORICO);

        printf("Status gravacao -> Pais:%d | Brinq:%d | Prop:%d | Emp:%d | Hist:%d\n",
               ok1, ok2, ok3, ok4, ok5);
    } else {
        /* 3. Na 2a execucao, imprime os dados lidos dos 5 arquivos */
        printf("\n--- DADOS CARREGADOS DO DISCO ---\n");
        printf("Pais (%d): %s e %s\n", qtdPais, pais[0].nome, pais[1].nome);
        printf("Brinquedos (%d): %s e %s\n", qtdBrinq, brinquedos[0].nome, brinquedos[1].nome);
        printf("Propostas (%d): ID %d (Retirada: %s)\n", qtdProp, propostas[0].id_proposta, propostas[0].retirada_data);
        printf("Emprestimos (%d): ID %d (Previsto: %s)\n", qtdEmp, emprestimos[0].id_emprestimo, emprestimos[0].data_devolucao_prevista);
        printf("Historico (%d): [%s] %s\n", qtdHist, logs[1].tipo_evento, logs[1].descricao);
    }

    desalocarVetorPais(pais);
    desalocarVetorBrinquedos(brinquedos);
    desalocarVetorPropostas(propostas);
    desalocarVetorEmprestimos(emprestimos);
    desalocarVetorHistorico(logs);

    return 0;
}