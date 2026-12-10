#include <stdio.h>
#include <stdlib.h>
#include "dados.h"
#include <string.h>


brinquedo *alocarVetorBrinquedos(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 1;
    }

    brinquedo *vetor = (brinquedo *) malloc(capacidade_inicial * sizeof(brinquedo));

    if (vetor == NULL) {
        printf("Erro: memoria insuficiente para iniciar brinquedos.\n");
        return NULL;
    }

    return vetor;
}

void cadastrarBrinquedo(brinquedo **vetor, int *quantidade, int *capacidade, brinquedo novo) {
    if (*quantidade == *capacidade) {
        int nova_capacidade = (*capacidade <= 0) ? 1 : (*capacidade) * 2;
        brinquedo *tmp = (brinquedo *) realloc(*vetor, nova_capacidade * sizeof(brinquedo));

        if (tmp == NULL) {
            printf("Erro: memoria insuficiente para expandir brinquedos.\n");
            return;
        }

        *vetor = tmp;
        *capacidade = nova_capacidade;
    }

    (*vetor)[*quantidade] = novo;
    (*quantidade)++;
}

int buscarBrinquedoPorId(const brinquedo *vetor, int quantidade, int id_buscado) {
    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_brinquedo == id_buscado) {
            return i;
        }
    }

    return -1;
}

int removerBrinquedo(brinquedo *vetor, int *quantidade, int id_remover) {
    int indice = buscarBrinquedoPorId(vetor, *quantidade, id_remover);

    if (indice == -1) {
        return 0;
    }

    for (int i = indice; i < (*quantidade) - 1; i++) {
        vetor[i] = vetor[i + 1];
    }

    (*quantidade)--;
    return 1;
}

void desalocarVetorBrinquedos(brinquedo *vetor) {
    if (vetor != NULL) {
        free(vetor);
    }
}



pai *alocarVetorPais(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 1;
    }

    pai *vetor = (pai *) malloc(capacidade_inicial * sizeof(pai));

    if (vetor == NULL) {
        printf("Erro: memoria insuficiente para iniciar pais.\n");
        return NULL;
    }

    return vetor;
}

void cadastrarPai(pai **vetor, int *quantidade, int *capacidade, pai novo) {
    if (*quantidade == *capacidade) {
        int nova_capacidade = (*capacidade <= 0) ? 1 : (*capacidade) * 2;
        pai *tmp = (pai *) realloc(*vetor, nova_capacidade * sizeof(pai));

        if (tmp == NULL) {
            printf("Erro: memoria insuficiente para expandir pais.\n");
            return;
        }

        *vetor = tmp;
        *capacidade = nova_capacidade;
    }

    (*vetor)[*quantidade] = novo;
    (*quantidade)++;
}

int buscarPaiPorId(const pai *vetor, int quantidade, int id_buscado) {
    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_pai == id_buscado) {
            return i;
        }
    }

    return -1;
}

int removerPai(pai *vetor, int *quantidade, int id_remover) {
    int indice = buscarPaiPorId(vetor, *quantidade, id_remover);

    if (indice == -1) {
        return 0;
    }

    for (int i = indice; i < (*quantidade) - 1; i++) {
        vetor[i] = vetor[i + 1];
    }

    (*quantidade)--;
    return 1;
}

void desalocarVetorPais(pai *vetor) {
    if (vetor != NULL) {
        free(vetor);
    }
}



proposta *alocarVetorPropostas(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 1;
    }

    proposta *vetor = (proposta *) malloc(capacidade_inicial * sizeof(proposta));

    if (vetor == NULL) {
        printf("Erro: memoria insuficiente para iniciar propostas.\n");
        return NULL;
    }

    return vetor;
}

void cadastrarProposta(proposta **vetor, int *quantidade, int *capacidade, proposta novo) {
    if (*quantidade == *capacidade) {
        int nova_capacidade = (*capacidade <= 0) ? 1 : (*capacidade) * 2;
        proposta *tmp = (proposta *) realloc(*vetor, nova_capacidade * sizeof(proposta));

        if (tmp == NULL) {
            printf("Erro: memoria insuficiente para expandir propostas.\n");
            return;
        }

        *vetor = tmp;
        *capacidade = nova_capacidade;
    }

    (*vetor)[*quantidade] = novo;
    (*quantidade)++;
}

int buscarPropostaPorId(const proposta *vetor, int quantidade, int id_buscado) {
    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_proposta == id_buscado) {
            return i;
        }
    }

    return -1;
}

int removerProposta(proposta *vetor, int *quantidade, int id_remover) {
    int indice = buscarPropostaPorId(vetor, *quantidade, id_remover);

    if (indice == -1) {
        return 0;
    }

    for (int i = indice; i < (*quantidade) - 1; i++) {
        vetor[i] = vetor[i + 1];
    }

    (*quantidade)--;
    return 1;
}

void desalocarVetorPropostas(proposta *vetor) {
    if (vetor != NULL) {
        free(vetor);
    }
}



emprestimo *alocarVetorEmprestimos(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 1;
    }

    emprestimo *vetor = (emprestimo *) malloc(capacidade_inicial * sizeof(emprestimo));

    if (vetor == NULL) {
        printf("Erro: memoria insuficiente para iniciar emprestimos.\n");
        return NULL;
    }

    return vetor;
}

void cadastrarEmprestimo(emprestimo **vetor, int *quantidade, int *capacidade, emprestimo novo) {
    if (*quantidade == *capacidade) {
        int nova_capacidade = (*capacidade <= 0) ? 1 : (*capacidade) * 2;
        emprestimo *tmp = (emprestimo *) realloc(*vetor, nova_capacidade * sizeof(emprestimo));

        if (tmp == NULL) {
            printf("Erro: memoria insuficiente para expandir emprestimos.\n");
            return;
        }

        *vetor = tmp;
        *capacidade = nova_capacidade;
    }

    (*vetor)[*quantidade] = novo;
    (*quantidade)++;
}

int buscarEmprestimoPorId(const emprestimo *vetor, int quantidade, int id_buscado) {
    for (int i = 0; i < quantidade; i++) {
        if (vetor[i].id_emprestimo == id_buscado) {
            return i;
        }
    }

    return -1;
}

void desalocarVetorEmprestimos(emprestimo *vetor) {
    if (vetor != NULL) {
        free(vetor);
    }
}



historico *alocarVetorHistorico(int capacidade_inicial) {
    if (capacidade_inicial <= 0) {
        capacidade_inicial = 1;
    }

    historico *vetor = (historico *) malloc(capacidade_inicial * sizeof(historico));

    if (vetor == NULL) {
        printf("Erro: memoria insuficiente para iniciar historico.\n");
        return NULL;
    }

    return vetor;
}

void registrarHistorico(historico **vetor, int *quantidade, int *capacidade, historico novo) {
    if (*quantidade == *capacidade) {
        int nova_capacidade = (*capacidade <= 0) ? 1 : (*capacidade) * 2;
        historico *tmp = (historico *) realloc(*vetor, nova_capacidade * sizeof(historico));

        if (tmp == NULL) {
            printf("Erro: memoria insuficiente para expandir historico.\n");
            return;
        }

        *vetor = tmp;
        *capacidade = nova_capacidade;
    }

    (*vetor)[*quantidade] = novo;
    (*quantidade)++;
}

void desalocarVetorHistorico(historico *vetor) {
    if (vetor != NULL) {
        free(vetor);
    }
}
