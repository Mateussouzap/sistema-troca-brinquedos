#ifndef DADOS_H
#define DADOS_H

#define LINHAS 3
#define COLUNAS 7

#define ARQ_BRINQUEDOS "data/brinquedos.dat"
#define ARQ_PAIS "data/pais.dat"
#define ARQ_PROPOSTAS "data/propostas.dat"
#define ARQ_EMPRESTIMOS "data/emprestimos.dat"
#define ARQ_HISTORICO "data/historico.dat"

typedef enum {
    disponivel,
    negociacao,
    emprestado,
    reservado,
} situacaoBrinquedo;

typedef struct Brinquedo {
    int id_brinquedo;
    int id_pai_dono;
    char nome[50];
    char link_fotos[100];
    char condicao[50];
    char descricao[150];
    situacaoBrinquedo situacao;
    int matriz_disponibilidade_b[3][7];
} brinquedo;

typedef struct Pai {
    int id_pai;
    char nome[50];
    char telefone[20];
    int matriz_pai[LINHAS][COLUNAS];
} pai;



typedef enum {
    rascunho,
    pendente,
    aceita,
    recusada,
    cancelada, 
} situacaoProposta;

typedef enum {
    manha,
    tarde,
    noite,
    indefinido
} turno;

typedef struct Proposta {
    int id_proposta;
    int id_brinquedo;
    int id_pai_interessado;
    int id_pai_doador;
    char retirada_data[17];
    turno turno_retirada;
    turno turno_devolucao;
    char devolucao_data[17];
    char retirada_endereco[100];
    char devolucao_endereco[100];
    situacaoProposta situacao;
    int id_ultimo_remetente;
} proposta;

typedef enum {
    ativo,
    devolvido
} situacaoEmprestimo;

typedef struct Emprestimo {
    int id_emprestimo;
    int id_proposta;
    int id_brinquedo;
    int id_pai_dono;
    int id_pai_interessado;
    char data_inicio[11];
    char data_devolucao_prevista[11];
    char data_devolucao_real[11];
    int dias_atraso;
    float valor_cobranca;
    situacaoEmprestimo situacao;
} emprestimo;

typedef struct RegistroHistorico {
    int id_registro;
    char data[11];
    char tipo_evento[30];
    char descricao[200];
} historico;

/* Brinquedo */
brinquedo *alocarVetorBrinquedos(int capacidade_inicial);
void cadastrarBrinquedo(brinquedo **vetor, int *quantidade, int *capacidade, brinquedo novo);
int buscarBrinquedoPorId(const brinquedo *vetor, int quantidade, int id_buscado);
int removerBrinquedo(brinquedo *vetor, int *quantidade, int id_remover);
void desalocarVetorBrinquedos(brinquedo *vetor);

/* Pai */
pai *alocarVetorPais(int capacidade_inicial);
void cadastrarPai(pai **vetor, int *quantidade, int *capacidade, pai novo);
int buscarPaiPorId(const pai *vetor, int quantidade, int id_buscado);
int removerPai(pai *vetor, int *quantidade, int id_remover);
void desalocarVetorPais(pai *vetor);
 
/* Proposta */
proposta *alocarVetorPropostas(int capacidade_inicial);
void cadastrarProposta(proposta **vetor, int *quantidade, int *capacidade, proposta novo);
int buscarPropostaPorId(const proposta *vetor, int quantidade, int id_buscado);
int removerProposta(proposta *vetor, int *quantidade, int id_remover);
void desalocarVetorPropostas(proposta *vetor);

/* Emprestimo */
emprestimo *alocarVetorEmprestimos(int capacidade_inicial);
void cadastrarEmprestimo(emprestimo **vetor, int *quantidade, int *capacidade, emprestimo novo);
int buscarEmprestimoPorId(const emprestimo *vetor, int quantidade, int id_buscado);
void desalocarVetorEmprestimos(emprestimo *vetor);

/* Historico */
historico *alocarVetorHistorico(int capacidade_inicial);
void registrarHistorico(historico **vetor, int *quantidade, int *capacidade, historico novo);
void desalocarVetorHistorico(historico *vetor);

int salvarBrinquedos(const brinquedo *vetor, int quantidade, const char *caminho);
int carregarBrinquedos(brinquedo **vetor, int *quantidade, int *capacidade, const char *caminho);

int salvarPais(const pai *vetor, int quantidade, const char *caminho);
int carregarPais(pai **vetor, int *quantidade, int *capacidade, const char *caminho);

int salvarPropostas(const proposta *vetor, int quantidade, const char *caminho);
int carregarPropostas(proposta **vetor, int *quantidade, int *capacidade, const char *caminho);

int salvarEmprestimos(const emprestimo *vetor, int quantidade, const char *caminho);
int carregarEmprestimos(emprestimo **vetor, int *quantidade, int *capacidade, const char *caminho);

int salvarHistorico(const historico *vetor, int quantidade, const char *caminho);
int carregarHistorico(historico **vetor, int *quantidade, int *capacidade, const char *caminho);

#endif
