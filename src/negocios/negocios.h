#ifndef NEGOCIOS_H
#define NEGOCIOS_H
#define LINHAS 3
#define COLUNAS 7

//structs pra botar no file de dados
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
    indefinido,
} turno;

typedef struct {

    int id_proposta;
    int id_brinquedo;
    int id_pai_interessado;
    int id_pai_doador;
    char retirada_data[11];
    turno turno_retirada;
    turno turno_devolucao;
    char devolucao_data[11];
    char retirada_endereco[100];
    char devolucao_endereco[100];
    situacaoProposta situacao;
    int id_proposta_mãe;

} proposta;
// incluir matriz de disponibilidade do brinquedo e do pai interessado na struct proposta


void inicializarDisponibilidade(int matriz[LINHAS][COLUNAS]);
void traduzirMatriz(int turno, int dia);
int verificarDisponibilidade(int matriz[LINHAS][COLUNAS], int matriz_2[LINHAS][COLUNAS]);
void bloquearPeriodo(int matriz[LINHAS][COLUNAS], int turno, int dia);
void liberarPeriodo(int matriz[LINHAS][COLUNAS], int turno, int dia);
int solicitarEmprestimo(brinquedo *b, pai *interessado, pai *doador, proposta *p);


#endif