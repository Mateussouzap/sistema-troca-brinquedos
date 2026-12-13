#include <stdio.h>
#include <string.h>
#include "dados/dados.h"
#include "negocios/negocios.h"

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
        desalocarVetorPais(pais);
        desalocarVetorBrinquedos(brinquedos);
        desalocarVetorPropostas(propostas);
        desalocarVetorEmprestimos(emprestimos);
        desalocarVetorHistorico(logs);
        return 1;
    }

    int stPais = carregarPais(&pais, &qtdPais, &capPais, ARQ_PAIS);
    int stBrinq = carregarBrinquedos(&brinquedos, &qtdBrinq, &capBrinq, ARQ_BRINQUEDOS);
    int stProp = carregarPropostas(&propostas, &qtdProp, &capProp, ARQ_PROPOSTAS);
    int stEmp = carregarEmprestimos(&emprestimos, &qtdEmp, &capEmp, ARQ_EMPRESTIMOS);
    int stHist = carregarHistorico(&logs, &qtdHist, &capHist, ARQ_HISTORICO);

    printf("Status carregamento -> Pais:%d | Brinq:%d | Prop:%d | Emp:%d | Hist:%d\n",
           stPais, stBrinq, stProp, stEmp, stHist);

    /* Zera o historico sem criar nenhum brinquedo ou outro registro */
    qtdHist = 0;

    int ok1 = salvarPais(pais, qtdPais, ARQ_PAIS);
    int ok2 = salvarBrinquedos(brinquedos, qtdBrinq, ARQ_BRINQUEDOS);
    int ok3 = salvarPropostas(propostas, qtdProp, ARQ_PROPOSTAS);
    int ok4 = salvarEmprestimos(emprestimos, qtdEmp, ARQ_EMPRESTIMOS);
    int ok5 = salvarHistorico(logs, qtdHist, ARQ_HISTORICO);

    printf("Status gravacao -> Pais:%d | Brinq:%d | Prop:%d | Emp:%d | Hist:%d\n",
           ok1, ok2, ok3, ok4, ok5);

    printf("\n--- RESUMO ATUAL ---\n");
    printf("Pais: %d | Brinquedos: %d | Propostas: %d | Emprestimos: %d | Historico: %d\n",
           qtdPais, qtdBrinq, qtdProp, qtdEmp, qtdHist);

    desalocarVetorPais(pais);
    desalocarVetorBrinquedos(brinquedos);
    desalocarVetorPropostas(propostas);
    desalocarVetorEmprestimos(emprestimos);
    desalocarVetorHistorico(logs);

    return 0;
}
