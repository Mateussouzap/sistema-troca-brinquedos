#define RAYGUI_IMPLEMENTATION
#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "dados.h"
#include "negocios.h"

typedef enum {
    telamenu,
    telacadastro,
    telalistagem,
    telahistorico,
    telalogin,
    telacadastropai,
    telapropostas,
    telapropostaspendentes,
    teladevolucao,
    telaemprestimos
} telaAtual;


void desenhargrade(int m[LINHAS][COLUNAS], float x, float y, float larg, float alt, bool editavel) {
    const char *dias[COLUNAS] = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sab"};
    const char *turnos[LINHAS] = {"Manha", "Tarde", "Noite"};

    for (int j = 0; j < COLUNAS; j++) {
        GuiLabel((Rectangle){x + j * larg, y - 20, larg, 20}, dias[j]);
    }
    for (int i = 0; i < LINHAS; i++) {
        GuiLabel((Rectangle){x - 55, y + i * alt, 55, alt}, turnos[i]);
        for (int j = 0; j < COLUNAS; j++) {
            Rectangle cel = {x + j * larg, y + i * alt, larg, alt};
            Color cor;
            if (m[i][j] == 1) cor = RAYWHITE;
            else cor = LIGHTGRAY;
            DrawRectangleRec(cel, cor);
            DrawRectangleLinesEx(cel, 1, GRAY);
            if (editavel && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointRec(GetMousePosition(), cel)) {
                m[i][j] = !m[i][j];
            }
        }
    }
}

void executarInterface(void) {


    int idbrinquedoalvo = -1,idpropostaalvo = -1;
    char retiradadata[11] = "";
    char devolucaodata[11] = "";
    char retiradaendereco[100] = "";
    char devolucaoendereco[100] = "";
    char msgproposta[120] = "";
    char msglistapropostas[120] = "";
    int turnoretidx = 0;
    int turnodevidx = 1;
    char datadevolucaoreal[11] = "";
    char msgdevolucao[160] = "";


    struct tm *tempo;
    char busca[50] = "";
    char nome[50] = "", nomepai[50] = "", telefonepai[20] = "";
    char link_fotos[100] = "";
    char condicao[50] = "";
    char data[11] = "";
    char descricao[150] = "";
    int caixaAtiva = 0;


    int quantidade = 0, capacidade = 20, quantidadecheck;
    int quantidadehistorico = 0, capacidadehistorico = 20, quantidadehistoricocheck;
    int quantidadeemprestimos = 0, capacidadeemprestimos = 20;
    int quantidadepropostas = 0, capacidadepropostas = 20, quantidadepropostascheck;
    int quantidadepais = 0, capacidadepais = 10, quantidadepaischeck;


    int proximoidbrinquedo = 1, proximoidhistorico = 1, proximoidemprestimo = 1;
    int proximoidproposta = 1, proximoidpai = 1, idemprestimoalvo = -1;

    int idpaiatual = 1;
    telaAtual tela = telalogin;

    brinquedo *brinquedos = alocarVetorBrinquedos(capacidade);
    if (brinquedos == NULL) {
        printf("Erro na alocacao dos brinquedos\n");
        return;
    }
    historico *historicos = alocarVetorHistorico(capacidadehistorico);
    if (historicos == NULL) {
        printf("Erro na alocacao do historico\n");
        desalocarVetorBrinquedos(brinquedos);
        return;
    }
    pai *pais = alocarVetorPais(capacidadepais);
    if (pais == NULL) {
        printf("Erro na alocacao dos pais\n");
        desalocarVetorBrinquedos(brinquedos);
        desalocarVetorHistorico(historicos);
        return;
    }
    proposta *propostas = alocarVetorPropostas(capacidadepropostas);
    if (propostas == NULL) {
        printf("Erro na alocacao das propostas\n");
        desalocarVetorBrinquedos(brinquedos);
        desalocarVetorHistorico(historicos);
        desalocarVetorPais(pais);
        return;
    }
    emprestimo *emprestimos = alocarVetorEmprestimos(capacidadeemprestimos);
    if (emprestimos == NULL) {
        printf("Erro na alocacao dos emprestimos\n");
        desalocarVetorBrinquedos(brinquedos);
        desalocarVetorHistorico(historicos);
        desalocarVetorPais(pais);
        desalocarVetorPropostas(propostas);
        return;
    }

    int brinquedopadrao = carregarBrinquedos(&brinquedos, &quantidade, &capacidade, ARQ_BRINQUEDOS);
    int historicopadrao = carregarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, ARQ_HISTORICO);
    int paispadrao = carregarPais(&pais, &quantidadepais, &capacidadepais, ARQ_PAIS);
    int propostaspadrao = carregarPropostas(&propostas, &quantidadepropostas, &capacidadepropostas, ARQ_PROPOSTAS);
    int emprestimospadrao = carregarEmprestimos(&emprestimos, &quantidadeemprestimos, &capacidadeemprestimos, ARQ_EMPRESTIMOS);


    int maior = 0;
    for (int i = 0; i < quantidade; i++) {
        if (brinquedos[i].id_brinquedo > maior) {
            maior = brinquedos[i].id_brinquedo;
        }
    }
    proximoidbrinquedo = maior + 1;

    int maiorhistorico = 0;
    for (int i = 0; i < quantidadehistorico; i++) {
        if (historicos[i].id_registro > maiorhistorico) {
            maiorhistorico = historicos[i].id_registro;
        }
    }
    proximoidhistorico = maiorhistorico + 1;

    int maioremprestimo = 0;
    for (int i = 0; i < quantidadeemprestimos; i++) {
        if (emprestimos[i].id_emprestimo > maioremprestimo) {
            maioremprestimo = emprestimos[i].id_emprestimo;
        }
    }
    proximoidemprestimo = maioremprestimo + 1;

    int maiorproposta = 0;
    for (int i = 0; i < quantidadepropostas; i++) {
        if (propostas[i].id_proposta > maiorproposta) {
            maiorproposta = propostas[i].id_proposta;
        }
    }
    proximoidproposta = maiorproposta + 1;

    int maiorpai = 0;
    for (int i = 0; i < quantidadepais; i++) {
        if (pais[i].id_pai > maiorpai) {
            maiorpai = pais[i].id_pai;
        }
    }
    proximoidpai = maiorpai + 1;

    InitWindow(800, 450, "Sistemas de troca de brinquedos");
    SetTargetFPS(60);

    Rectangle caixanomepai = {300, 120, 250, 30};
    Rectangle caixatelefonepai = {300, 190, 250, 30};
    Rectangle caixas[4] = {
        {20, 60, 150, 30},
        {170, 60, 150, 30},
        {320, 60, 150, 30},
        {470, 60, 150, 30}};
    Rectangle caixabusca = {90, 50, 250, 30};
    bool clickcaixa = false;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);


        if (tela == telalogin) {
            GuiLabel((Rectangle){300, 60, 300, 24}, "Quem esta usando o sistema?");

            if (quantidadepais == 0) {
                GuiLabel((Rectangle){300, 120, 300, 24}, "Nenhum pai cadastrado.");
            }

            for (int i = 0; i < quantidadepais; i++) {
                if (GuiButton((Rectangle){570 - (i % 4) * 185, 100 + (i / 4) * 50, 170, 40}, pais[i].nome)) {
                    idpaiatual = pais[i].id_pai;
                    tela = telamenu;
                }
            }
            if (GuiButton((Rectangle){300, 380, 200, 40}, "Novo pai")) {
                tela = telacadastropai;
            }
        }


        else if (tela == telacadastropai) {
            GuiLabel((Rectangle){300, 60, 300, 24}, "Cadastro de novo pai");
            GuiLabel((Rectangle){300, 100, 250, 20}, "Nome");
            GuiLabel((Rectangle){300, 170, 250, 20}, "Telefone");

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                !CheckCollisionPointRec(GetMousePosition(), caixanomepai) &&
                !CheckCollisionPointRec(GetMousePosition(), caixatelefonepai))
                caixaAtiva = 0;

            if (GuiTextBox(caixanomepai, nomepai, 50, caixaAtiva == 6)) {
                caixaAtiva = 6;
            }
            if (GuiTextBox(caixatelefonepai, telefonepai, 20, caixaAtiva == 7)) {
                caixaAtiva = 7;
            }

            if (GuiButton((Rectangle){300, 240, 200, 40}, "Cadastrar pai")) {
                if (nomepai[0] != '\0' && telefonepai[0] != '\0') {
                    pai novopai = {0};
                    inicializarDisponibilidade(novopai.matriz_pai, 1);
                    quantidadepaischeck = quantidadepais;
                    novopai.id_pai = proximoidpai;
                    strcpy(novopai.nome, nomepai);
                    strcpy(novopai.telefone, telefonepai);
                    cadastrarPai(&pais, &quantidadepais, &capacidadepais, novopai);

                    if (quantidadepaischeck < quantidadepais) {
                        proximoidpai++;
                        memset(nomepai, 0, sizeof(nomepai));
                        memset(telefonepai, 0, sizeof(telefonepai));
                        caixaAtiva = 0;
                        tela = telalogin;
                    }
                }
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telalogin;
                caixaAtiva = 0;
            }
        }

        else if (tela == telaemprestimos) {
            GuiLabel((Rectangle){20, 20, 360, 24}, "Emprestimos");

            int linha = 0;
            int achou = 0;
            for (int i = 0; i < quantidadeemprestimos; i++) {
                if (emprestimos[i].id_pai_dono == idpaiatual || emprestimos[i].id_pai_interessado == idpaiatual) {
                    achou = 1;
                    int idxb = buscarBrinquedoPorId(brinquedos, quantidade, emprestimos[i].id_brinquedo);
                    const char *nomeb = (idxb != -1) ? brinquedos[idxb].nome : "Brinquedo";
                    const char *st = (emprestimos[i].situacao == ativo) ? "ativo" : "devolvido";

                    GuiLabel((Rectangle){20, 65 + linha * 34, 470, 24},
                             TextFormat("%d - %s - %s (Prev: %s)",emprestimos[i].id_emprestimo, nomeb, st,emprestimos[i].data_devolucao_prevista));

                    if (emprestimos[i].situacao == ativo) {
                        if (GuiButton((Rectangle){500, 65 + linha * 34, 130, 26}, "Devolver")) {idemprestimoalvo = emprestimos[i].id_emprestimo;msgdevolucao[0] = '\0';

                            time_t agora = time(NULL);
                            tempo = localtime(&agora);
                            strftime(datadevolucaoreal, sizeof(datadevolucaoreal), "%Y-%m-%d", tempo);

                            tela = teladevolucao;
                        }
                    }
                    linha++;
                }
            }

            if (!achou) {
                GuiLabel((Rectangle){20, 65, 320, 24}, "Nenhum emprestimo encontrado.");
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
            }
        }

        else if (tela == teladevolucao) {
            GuiLabel((Rectangle){20, 20, 360, 24}, "Devolucao e cobranca");

            int idxemp = buscarEmprestimoPorId(emprestimos, quantidadeemprestimos, idemprestimoalvo);
            if (idxemp == -1) {
                GuiLabel((Rectangle){20, 65, 300, 24}, "Emprestimo nao encontrado.");
            } else {
                int idxb = buscarBrinquedoPorId(brinquedos, quantidade, emprestimos[idxemp].id_brinquedo);
                int idxdoador = buscarPaiPorId(pais, quantidadepais, emprestimos[idxemp].id_pai_dono);
                int idxint = buscarPaiPorId(pais, quantidadepais, emprestimos[idxemp].id_pai_interessado);

                GuiLabel((Rectangle){20, 60, 540, 22},
                         TextFormat("Emprestimo %d | Brinquedo: %s | Situacao: %s",emprestimos[idxemp].id_emprestimo,idxb != -1 ? brinquedos[idxb].nome : "Desconhecido",emprestimos[idxemp].situacao == ativo ? "ativo" : "devolvido"));

                GuiLabel((Rectangle){20, 88, 540, 22},
                         TextFormat("Dono: %s | Interessado: %s",
                                    idxdoador != -1 ? pais[idxdoador].nome : "?",
                                    idxint != -1 ? pais[idxint].nome : "?"));

                GuiLabel((Rectangle){20, 116, 540, 22},
                         TextFormat("Inicio: %s | Previsto: %s",
                                    emprestimos[idxemp].data_inicio,
                                    emprestimos[idxemp].data_devolucao_prevista));

                GuiLabel((Rectangle){20, 152, 260, 20}, "Data devolucao (AAAA-MM-DD)");
                if (GuiTextBox((Rectangle){20, 174, 180, 30}, datadevolucaoreal, 11, caixaAtiva == 14)) {
                    caixaAtiva = 14;
                }

                if (emprestimos[idxemp].situacao == ativo) {
                    if (GuiButton((Rectangle){20, 220, 190, 34}, "Confirmar devolucao")) {
                        int err = finalizaEmprestimo(&emprestimos[idxemp],(idxb != -1) ? &brinquedos[idxb] : NULL,idpaiatual,datadevolucaoreal,propostas, quantidadepropostas,emprestimos, quantidadeemprestimos);

                        if (err == 0) {
                            int idxprop = buscarPropostaPorId(propostas, quantidadepropostas, emprestimos[idxemp].id_proposta);
                            if (idxprop != -1 && idxb != -1) {
                                int diaret = obterDiaSemana(propostas[idxprop].retirada_data);
                                int diadev = obterDiaSemana(propostas[idxprop].devolucao_data);

                                if (diaret != -1 && propostas[idxprop].turno_retirada != indefinido) {
                                    liberarPeriodo(brinquedos[idxb].matriz_disponibilidade_b, propostas[idxprop].turno_retirada, diaret);
                                    if (idxdoador != -1) liberarPeriodo(pais[idxdoador].matriz_pai, propostas[idxprop].turno_retirada, diaret);
                                    if (idxint != -1) liberarPeriodo(pais[idxint].matriz_pai, propostas[idxprop].turno_retirada, diaret);
                                }
                                if (diadev != -1 && propostas[idxprop].turno_devolucao != indefinido) {
                                    liberarPeriodo(brinquedos[idxb].matriz_disponibilidade_b, propostas[idxprop].turno_devolucao, diadev);
                                    if (idxdoador != -1) liberarPeriodo(pais[idxdoador].matriz_pai, propostas[idxprop].turno_devolucao, diadev);
                                    if (idxint != -1) liberarPeriodo(pais[idxint].matriz_pai, propostas[idxprop].turno_devolucao, diadev);
                                }
                            }

                            historico nh = {0};
                            time_t agora = time(NULL);
                            tempo = localtime(&agora);
                            strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                            quantidadehistoricocheck = quantidadehistorico;

                            nh.id_registro = proximoidhistorico;
                            strcpy(nh.data, data);
                            strcpy(nh.tipo_evento, "Devolucao");
                            snprintf(nh.descricao, sizeof(nh.descricao),
                                     "Emprestimo %d devolvido (%s) | Atraso: %d dia(s) | Cobranca: R$ %.2f",
                                     emprestimos[idxemp].id_emprestimo,
                                     emprestimos[idxemp].data_devolucao_real,
                                     emprestimos[idxemp].dias_atraso,
                                     emprestimos[idxemp].valor_cobranca);

                            registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, nh);
                            if (quantidadehistoricocheck < quantidadehistorico) {
                                proximoidhistorico++;
                            }

                            salvarEmprestimos(emprestimos, quantidadeemprestimos, ARQ_EMPRESTIMOS);
                            salvarBrinquedos(brinquedos, quantidade, ARQ_BRINQUEDOS);
                            salvarPais(pais, quantidadepais, ARQ_PAIS);
                            salvarHistorico(historicos, quantidadehistorico, ARQ_HISTORICO);

                            snprintf(msgdevolucao, sizeof(msgdevolucao),
                                     "Devolvido! Atraso: %d dia(s) | Cobranca: R$ %.2f",
                                     emprestimos[idxemp].dias_atraso,
                                     emprestimos[idxemp].valor_cobranca);
                        } else if (err == 5) {
                            strcpy(msgdevolucao, "Apenas o dono do brinquedo pode confirmar a devolucao.");
                        } else if (err == 6 || err == 9) {
                            strcpy(msgdevolucao, "Data invalida ou anterior ao inicio (use AAAA-MM-DD).");
                        } else {
                            snprintf(msgdevolucao, sizeof(msgdevolucao), "Nao foi possivel finalizar (erro %d).", err);
                        }
                    }
                }

                GuiLabel((Rectangle){20, 270, 560, 24},
                         TextFormat("Atraso: %d dia(s) | Cobranca: R$ %.2f",emprestimos[idxemp].dias_atraso,emprestimos[idxemp].valor_cobranca));

                if (msgdevolucao[0] != '\0') {
                    GuiLabel((Rectangle){20, 302, 560, 24}, msgdevolucao);
                }
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                caixaAtiva = 0;
                msgdevolucao[0] = '\0';
                idemprestimoalvo = -1;
                tela = telaemprestimos;
            }
        }



        else if (tela == telamenu) {
            GuiLabel((Rectangle){300, 80, 200, 24}, "Troca de brinquedos");
            if (GuiButton((Rectangle){300, 130, 200, 40}, "Cadastrar brinquedo")) {
                tela = telacadastro;
            }
            if (GuiButton((Rectangle){300, 190, 200, 40}, "Ver brinquedos")) {
                tela = telalistagem;
            }
            if (GuiButton((Rectangle){300, 250, 200, 40}, "Historico de brinquedos")) {
                tela = telahistorico;
            }
            if (GuiButton((Rectangle){300, 310, 200, 40}, "Propostas pendentes")) {
                msglistapropostas[0] = '\0';
                tela = telapropostaspendentes;
            }
                if (GuiButton((Rectangle){300, 370, 200, 35}, "Emprestimos")) {
                msgdevolucao[0] = '\0';
                tela = telaemprestimos;
            }


            int posicaopai = buscarPaiPorId(pais, quantidadepais, idpaiatual);
            if (posicaopai != -1) {
                GuiLabel((Rectangle){20, 20, 400, 24}, TextFormat("Usuario: %s", pais[posicaopai].nome));
            }
            if (GuiButton((Rectangle){600, 20, 150, 30}, "Trocar usuario")) {
                tela = telalogin;
            }
        }


        else if (tela == telapropostaspendentes) {
            GuiLabel((Rectangle){20, 20, 340, 24}, "Propostas pendentes");

            int ylinha = 60;
            int achou = 0;

            for (int i = 0; i < quantidadepropostas; i++) {
                if (propostas[i].situacao == pendente &&
                    (propostas[i].id_pai_doador == idpaiatual || propostas[i].id_pai_interessado == idpaiatual)) {

                    achou = 1;
                    int idxb = buscarBrinquedoPorId(brinquedos, quantidade, propostas[i].id_brinquedo);
                    int idxint = buscarPaiPorId(pais, quantidadepais, propostas[i].id_pai_interessado);
                    int idxdoador = buscarPaiPorId(pais, quantidadepais, propostas[i].id_pai_doador);

                    const char *nomebrinq;
                    if (idxb == -1) {
                        nomebrinq = "Brinquedo";
                    } else {
                        nomebrinq = brinquedos[idxb].nome;
                    }

                    GuiLabel((Rectangle){20, ylinha, 430, 24},
                             TextFormat("%d - %s - Retirada: %s - Devolucao: %s",
                                        propostas[i].id_proposta, nomebrinq,
                                        propostas[i].retirada_data, propostas[i].devolucao_data));

                    if (idpaiatual != propostas[i].id_ultimo_remetente) {
                        if (GuiButton((Rectangle){460, ylinha, 80, 24}, "Aceitar")) {
                            if (idxb != -1 && idxint != -1 && idxdoador != -1) {
                                int err = aceitarProposta(&propostas[i], &brinquedos[idxb], &pais[idxdoador], &pais[idxint],
                                                        propostas, quantidadepropostas, emprestimos, quantidadeemprestimos, idpaiatual);
                                if (err == 0) {
                                    int diaret = obterDiaSemana(propostas[i].retirada_data);
                                    int diadev = obterDiaSemana(propostas[i].devolucao_data);
                                    if (diaret != -1) {
                                        bloquearPeriodo(brinquedos[idxb].matriz_disponibilidade_b, propostas[i].turno_retirada, diaret);
                                        bloquearPeriodo(pais[idxdoador].matriz_pai, propostas[i].turno_retirada, diaret);
                                        bloquearPeriodo(pais[idxint].matriz_pai, propostas[i].turno_retirada, diaret);
                                    }
                                    if (diadev != -1) {
                                        bloquearPeriodo(brinquedos[idxb].matriz_disponibilidade_b, propostas[i].turno_devolucao, diadev);
                                        bloquearPeriodo(pais[idxdoador].matriz_pai, propostas[i].turno_devolucao, diadev);
                                        bloquearPeriodo(pais[idxint].matriz_pai, propostas[i].turno_devolucao, diadev);
                                    }

                                    emprestimo novoemp = {0};

                                    int remetenteEmp = (idpaiatual == brinquedos[idxb].id_pai_dono) ? idpaiatual : brinquedos[idxb].id_pai_dono;
                                    int errEmp = efetivarEmprestimo(&novoemp,&propostas[i],&brinquedos[idxb],emprestimos,quantidadeemprestimos,propostas[i].retirada_data,remetenteEmp);

                                    if (errEmp == 0) {
                                        novoemp.id_emprestimo = proximoidemprestimo;
                                        int qtdEmpAntes = quantidadeemprestimos;
                                        cadastrarEmprestimo(&emprestimos, &quantidadeemprestimos, &capacidadeemprestimos, novoemp);
                                        if (quantidadeemprestimos > qtdEmpAntes) {
                                            proximoidemprestimo++;
                                        }
                                        salvarEmprestimos(emprestimos, quantidadeemprestimos, ARQ_EMPRESTIMOS);
                                        salvarBrinquedos(brinquedos, quantidade, ARQ_BRINQUEDOS);
                                    }

                                    historico nh = {0};
                                    time_t agora = time(NULL);
                                    tempo = localtime(&agora);
                                    strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                                    quantidadehistoricocheck = quantidadehistorico;

                                    nh.id_registro = proximoidhistorico;
                                    strcpy(nh.data, data);
                                    strcpy(nh.tipo_evento, "Aceite");
                                    snprintf(nh.descricao, sizeof(nh.descricao),
                                            "Aceitou proposta %d (%s)",
                                            propostas[i].id_proposta, nomebrinq);

                                    registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, nh);
                                    if (quantidadehistoricocheck < quantidadehistorico) {
                                        proximoidhistorico++;
                                    }

                                    strcpy(msglistapropostas, errEmp == 0 ? "Proposta aceita e emprestimo criado" : "Proposta aceita");
                                } else {
                                    strcpy(msglistapropostas, "Erro ao aceitar proposta");
                                }
                            }
                        }

                        if (GuiButton((Rectangle){548, ylinha, 80, 24}, "Recusar")) {
                            if (idxb != -1 && idxint != -1 && idxdoador != -1) {
                                int err = recusarProposta(&propostas[i], &brinquedos[idxb], &pais[idxdoador], &pais[idxint],
                                                          propostas, quantidadepropostas, idpaiatual);
                                if (err == 0) {
                                    historico nh = {0};
                                    time_t agora = time(NULL);
                                    tempo = localtime(&agora);
                                    strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                                    quantidadehistoricocheck = quantidadehistorico;

                                    nh.id_registro = proximoidhistorico;
                                    strcpy(nh.data, data);
                                    strcpy(nh.tipo_evento, "Recusa");
                                    snprintf(nh.descricao, sizeof(nh.descricao),
                                            "Recusou proposta %d (%s)",
                                            propostas[i].id_proposta, nomebrinq);

                                    registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, nh);
                                    if (quantidadehistoricocheck < quantidadehistorico) {
                                        proximoidhistorico++;
                                    }

                                    strcpy(msglistapropostas, "Proposta recusada");

                                } else {
                                    strcpy(msglistapropostas, "Erro ao recusar proposta");
                                }
                            }
                        }
                        if (GuiButton((Rectangle){636, ylinha, 110, 24}, "Contrapor")) {
                            idpropostaalvo = propostas[i].id_proposta;
                            idbrinquedoalvo = propostas[i].id_brinquedo;
                            strcpy(retiradadata, propostas[i].retirada_data);
                            strcpy(devolucaodata, propostas[i].devolucao_data);
                            strcpy(retiradaendereco, propostas[i].retirada_endereco);
                            strcpy(devolucaoendereco, propostas[i].devolucao_endereco);
                            turnoretidx = propostas[i].turno_retirada;
                            turnodevidx = propostas[i].turno_devolucao;
                            msgproposta[0] = '\0';
                            tela = telapropostas;
                        }
                    } else {
                        GuiLabel((Rectangle){460, ylinha, 180, 24}, "Aguardando resposta");
                    }

                    ylinha += 34;
                }
            }

            if (!achou) {
                GuiLabel((Rectangle){20, 65, 300, 24}, "Nenhuma proposta pendente.");
            }

            if (msglistapropostas[0] != '\0') {
                GuiLabel((Rectangle){20, 360, 420, 24}, msglistapropostas);
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                msglistapropostas[0] = '\0';
                tela = telamenu;
            }
        }


        else if (tela == telacadastro) {
            GuiLabel((Rectangle){20, 20, 200, 24}, "Cadastro de Brinquedos");
            GuiLabel((Rectangle){20, 40, 150, 20}, "Nome");
            GuiLabel((Rectangle){170, 40, 150, 20}, "Link das fotos");
            GuiLabel((Rectangle){320, 40, 150, 20}, "Condicao");
            GuiLabel((Rectangle){470, 40, 150, 20}, "Descricao");

            clickcaixa = false;
            for (int i = 0; i < 4; i++) {
                if (CheckCollisionPointRec(GetMousePosition(), caixas[i]))
                    clickcaixa = true;
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && clickcaixa == false)
                caixaAtiva = 0;

            if (GuiTextBox(caixas[0], nome, 50, caixaAtiva == 1)) {
                caixaAtiva = 1;
            }
            if (GuiTextBox(caixas[1], link_fotos, 100, caixaAtiva == 2)) {
                caixaAtiva = 2;
            }
            if (GuiTextBox(caixas[2], condicao, 50, caixaAtiva == 3)) {
                caixaAtiva = 3;
            }
            if (GuiTextBox(caixas[3], descricao, 150, caixaAtiva == 4)) {
                caixaAtiva = 4;
            }

            if (GuiButton((Rectangle){20, 90, 200, 30}, "Cadastrar") &&
                nome[0] != '\0' && link_fotos[0] != '\0' && condicao[0] != '\0' && descricao[0] != '\0') {

                historico novohist = {0};
                brinquedo novo = {0};
                time_t agora = time(NULL);
                tempo = localtime(&agora);
                strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                quantidadehistoricocheck = quantidadehistorico;
                quantidadecheck = quantidade;

                novo.situacao = disponivel;
                novo.id_brinquedo = proximoidbrinquedo;
                novo.id_pai_dono = idpaiatual;
                inicializarDisponibilidade(novo.matriz_disponibilidade_b, 1);
                strcpy(novo.nome, nome);
                strcpy(novo.link_fotos, link_fotos);
                strcpy(novo.condicao, condicao);
                strcpy(novo.descricao, descricao);
                cadastrarBrinquedo(&brinquedos, &quantidade, &capacidade, novo);

                novohist.id_registro = proximoidhistorico;
                strcpy(novohist.data, data);
                strcpy(novohist.tipo_evento, "Cadastro");
                strcpy(novohist.descricao, "Cadastrou: ");
                strcat(novohist.descricao, nome);

                if (quantidadecheck < quantidade) {
                    registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, novohist);
                    proximoidbrinquedo++;
                    memset(nome, 0, sizeof(nome));
                    memset(link_fotos, 0, sizeof(link_fotos));
                    memset(condicao, 0, sizeof(condicao));
                    memset(descricao, 0, sizeof(descricao));
                }
                if (quantidadehistoricocheck < quantidadehistorico) {
                    proximoidhistorico++;
                }
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
                caixaAtiva = 0;
            }
        }

        else if (tela == telalistagem) {
            GuiLabel((Rectangle){20, 20, 200, 24}, "Brinquedos cadastrados");
            GuiLabel((Rectangle){20, 50, 70, 30}, "Buscar:");

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                !CheckCollisionPointRec(GetMousePosition(), caixabusca))
                caixaAtiva = 0;

            if (GuiTextBox(caixabusca, busca, 50, caixaAtiva == 5)) {
                caixaAtiva = 5;
            }

            int linha = 0;
            for (int i = 0; i < quantidade; i++) {
                const char *situacaoat;
                if (brinquedos[i].situacao == 0) situacaoat = "disponivel";
                else if (brinquedos[i].situacao == 1) situacaoat = "negociacao";
                else if (brinquedos[i].situacao == 2) situacaoat = "emprestado";
                else if (brinquedos[i].situacao == 3) situacaoat = "reservado";
                else situacaoat = "desconhecida";

                if (strstr(brinquedos[i].nome, busca) != NULL || strstr(situacaoat, busca) != NULL) {

                    int idxdono = buscarPaiPorId(pais, quantidadepais, brinquedos[i].id_pai_dono);
                    const char *nomedono;
                    if (idxdono != -1) {
                        nomedono = pais[idxdono].nome;
                    } else {
                        nomedono = "Desconhecido";
                    }

                    GuiLabel((Rectangle){20, 100 + linha * 30, 400, 24},
                             TextFormat("%d - %s - %s (Dono: %s)", brinquedos[i].id_brinquedo,
                                        brinquedos[i].nome, situacaoat, nomedono));

                    if (brinquedos[i].situacao == disponivel && brinquedos[i].id_pai_dono != idpaiatual) {
                        if (GuiButton((Rectangle){430, 100 + linha * 30, 100, 24}, "Propor")) {
                            idpropostaalvo = -1;
                            idbrinquedoalvo = brinquedos[i].id_brinquedo;
                            msgproposta[0] = '\0';
                            tela = telapropostas;
                        }
                    }
                    linha++;
                }
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
            }
        }

        else if (tela == telapropostas) {
            if (idpropostaalvo == -1) {
                GuiLabel((Rectangle){20, 20, 300, 24}, "Nova proposta de emprestimo");
            } else {
                GuiLabel((Rectangle){20, 20, 300, 24}, "Contraproposta de emprestimo");
            }

            GuiLabel((Rectangle){20, 60, 175, 20}, "Data retirada (AAAA-MM-DD)");
            if (GuiTextBox((Rectangle){20, 82, 160, 28}, retiradadata, 11, caixaAtiva == 8)) caixaAtiva = 8;

            GuiLabel((Rectangle){200, 60, 175, 20}, "Data devolucao (AAAA-MM-DD)");
            if (GuiTextBox((Rectangle){200, 82, 160, 28}, devolucaodata, 11, caixaAtiva == 9)) caixaAtiva = 9;

            GuiLabel((Rectangle){20, 120, 200, 20}, "Turno retirada (0=M, 1=T, 2=N)");
            if (GuiSpinner((Rectangle){20, 142, 120, 28}, NULL, &turnoretidx, 0, 2, caixaAtiva == 10)) caixaAtiva = 10;

            GuiLabel((Rectangle){200, 120, 200, 20}, "Turno devolucao (0=M, 1=T, 2=N)");
            if (GuiSpinner((Rectangle){200, 142, 120, 28}, NULL, &turnodevidx, 0, 2, caixaAtiva == 11)) caixaAtiva = 11;

            GuiLabel((Rectangle){20, 180, 200, 20}, "Endereco retirada");
            if (GuiTextBox((Rectangle){20, 202, 340, 28}, retiradaendereco, 100, caixaAtiva == 12)) caixaAtiva = 12;

            GuiLabel((Rectangle){20, 240, 200, 20}, "Endereco devolucao");
            if (GuiTextBox((Rectangle){20, 262, 340, 28}, devolucaoendereco, 100, caixaAtiva == 13)) caixaAtiva = 13;

  
            int idxbg = buscarBrinquedoPorId(brinquedos, quantidade, idbrinquedoalvo);
            int idpaiint = idpaiatual;
            if (idpropostaalvo != -1) {
                int idxcp = buscarPropostaPorId(propostas, quantidadepropostas, idpropostaalvo);
                if (idxcp != -1) {
                    idpaiint = propostas[idxcp].id_pai_interessado;
                }
            }
            int idxint = buscarPaiPorId(pais, quantidadepais, idpaiint);
            int idxdoador = -1;
            if (idxbg != -1) {
                idxdoador = buscarPaiPorId(pais, quantidadepais, brinquedos[idxbg].id_pai_dono);
            }

            GuiLabel((Rectangle){415, 42, 370, 20}, "Disponibilidade conjunta (branco = livre)");
            if (idxbg != -1 && idxint != -1 && idxdoador != -1) {
                int gradeCombinada[LINHAS][COLUNAS];

                for (int i = 0; i < LINHAS; i++) {
                    for (int j = 0; j < COLUNAS; j++) {
                        if (brinquedos[idxbg].matriz_disponibilidade_b[i][j] == 1 &&
                            pais[idxint].matriz_pai[i][j] == 1 &&
                            pais[idxdoador].matriz_pai[i][j] == 1) {
                            gradeCombinada[i][j] = 1;
                        } else {
                            gradeCombinada[i][j] = 0;
                        }
                    }
                }

                desenhargrade(gradeCombinada, 470, 100, 45, 32, false);
            }

            const char *rotulobotao = "Enviar proposta";
            if (idpropostaalvo != -1) rotulobotao = "Contrapropor";           
            if (GuiButton((Rectangle){20, 310, 180, 35}, rotulobotao)) {
                int diaret = obterDiaSemana(retiradadata);
                int diadev = obterDiaSemana(devolucaodata);
            

                if (idxbg == -1 || idxint == -1 || idxdoador == -1) {
                    strcpy(msgproposta, "Proposta nao permitida.");
                } else if (diaret == -1 || diadev == -1) {
                    strcpy(msgproposta, "Data invalida (use AAAA-MM-DD)");
                } else if (brinquedos[idxbg].matriz_disponibilidade_b[turnoretidx][diaret] == 0 || pais[idxint].matriz_pai[turnoretidx][diaret] == 0 || pais[idxdoador].matriz_pai[turnoretidx][diaret] == 0) {
                    strcpy(msgproposta, "Retirada em horario indisponivel");
                } else if (brinquedos[idxbg].matriz_disponibilidade_b[turnodevidx][diadev] == 0 || pais[idxint].matriz_pai[turnodevidx][diadev] == 0 || pais[idxdoador].matriz_pai[turnodevidx][diadev] == 0) {
                    strcpy(msgproposta, "Devolucao em horario indisponivel");
                } else if (idpropostaalvo != -1) {
                    int idxp = buscarPropostaPorId(propostas, quantidadepropostas, idpropostaalvo);
                    if (idxp == -1) {
                        strcpy(msgproposta, "Proposta nao encontrada.");
                    } else {
                        proposta nova = {0};
                        strcpy(nova.retirada_data, retiradadata);
                        strcpy(nova.devolucao_data, devolucaodata);
                        nova.turno_retirada = (turno)turnoretidx;
                        nova.turno_devolucao = (turno)turnodevidx;
                        strcpy(nova.retirada_endereco, retiradaendereco);
                        strcpy(nova.devolucao_endereco, devolucaoendereco);

                        int errc = contraproposta(&propostas[idxp], nova, &brinquedos[idxbg],
                                                &pais[idxint], &pais[idxdoador], idpaiatual);
                        if (errc == 0) {
                            historico nh = {0};
                            time_t agora = time(NULL);
                            tempo = localtime(&agora);
                            strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                            quantidadehistoricocheck = quantidadehistorico;
                            nh.id_registro = proximoidhistorico;
                            strcpy(nh.data, data);
                            strcpy(nh.tipo_evento, "Contraproposta");
                            strcpy(nh.descricao, "Contraproposta no brinquedo ");
                            strncat(nh.descricao, brinquedos[idxbg].nome,
                                    sizeof(nh.descricao) - strlen(nh.descricao) - 1);
                            registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, nh);
                            if (quantidadehistoricocheck < quantidadehistorico) proximoidhistorico++;

                            retiradadata[0] = '\0';
                            devolucaodata[0] = '\0';
                            retiradaendereco[0] = '\0';
                            devolucaoendereco[0] = '\0';
                            idpropostaalvo = -1;
                            idbrinquedoalvo = -1;
                            caixaAtiva = 0;
                            strcpy(msglistapropostas, "Contraproposta enviada");
                            tela = telapropostaspendentes;
                        } else {
                            strcpy(msgproposta, "Contraproposta invalida (confira datas e turnos).");
                        }
                    }
                }   else{
                    proposta ptemp = {0};
                    if (solicitarEmprestimo(&brinquedos[idxbg], &pais[idxint], &pais[idxdoador], &ptemp) == 0) {

                        strcpy(ptemp.retirada_data, retiradadata);
                        strcpy(ptemp.devolucao_data, devolucaodata);
                        ptemp.turno_retirada = (turno)turnoretidx;
                        ptemp.turno_devolucao = (turno)turnodevidx;
                        strcpy(ptemp.retirada_endereco, retiradaendereco);
                        strcpy(ptemp.devolucao_endereco, devolucaoendereco);

                        int errfin = finalizarSolicitacao(&ptemp, &brinquedos[idxbg], &pais[idxint], &pais[idxdoador]);
                        if (errfin == 0) {
                            ptemp.id_proposta = proximoidproposta;
                            quantidadepropostascheck = quantidadepropostas;
                            cadastrarProposta(&propostas, &quantidadepropostas, &capacidadepropostas, ptemp);

                            if (quantidadepropostascheck < quantidadepropostas) {
                                proximoidproposta++;

                                historico nh = {0};
                                time_t agora = time(NULL);
                                tempo = localtime(&agora);
                                strftime(data, sizeof(data), "%Y-%m-%d", tempo);
                                quantidadehistoricocheck = quantidadehistorico;
                                nh.id_registro = proximoidhistorico;
                                strcpy(nh.data, data);
                                strcpy(nh.tipo_evento, "Proposta");
                                strcpy(nh.descricao, "Proposta no brinquedo ");
                                strncat(nh.descricao, brinquedos[idxbg].nome,
                                        sizeof(nh.descricao) - strlen(nh.descricao) - 1);
                                registrarHistorico(&historicos, &quantidadehistorico, &capacidadehistorico, nh);
                                if (quantidadehistoricocheck < quantidadehistorico) proximoidhistorico++;

                                retiradadata[0] = '\0';
                                devolucaodata[0] = '\0';
                                retiradaendereco[0] = '\0';
                                devolucaoendereco[0] = '\0';
                                idbrinquedoalvo = -1;
                                caixaAtiva = 0;
                                strcpy(msgproposta, "Proposta enviada!");
                                tela = telalistagem;
                            } else {
                                strcpy(msgproposta, "Erro ao salvar proposta.");
                            }
                        } else {
                            strcpy(msgproposta, "Dados da proposta invalidos.");
                        }
                    } else {
                        strcpy(msgproposta, "Proposta nao permitida.");
                    }
                }
            }

            if (msgproposta[0] != '\0') {
                GuiLabel((Rectangle){220, 315, 350, 24}, msgproposta);
            }

            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                caixaAtiva = 0;
                msgproposta[0] = '\0';
                if (idpropostaalvo != -1) {
                    retiradadata[0] = '\0';
                    devolucaodata[0] = '\0';
                    retiradaendereco[0] = '\0';
                    devolucaoendereco[0] = '\0';
                    tela = telapropostaspendentes;
                } else {
                    tela = telalistagem;
                }
                idpropostaalvo = -1;
                idbrinquedoalvo = -1;
            }
        }


        else if (tela == telahistorico) {
            GuiLabel((Rectangle){20, 20, 200, 24}, "Historico de brinquedos");
            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
            }
            int inicio = 0;
            if (quantidadehistorico > 10) {
                inicio = quantidadehistorico - 10;
            }

            GuiLabel((Rectangle){20, 60, 500, 24},
            TextFormat("Ultimos registros (total: %d)", quantidadehistorico));

            for (int i = inicio; i < quantidadehistorico; i++) {
                GuiLabel((Rectangle){20, 100 + (i - inicio) * 30, 740, 24},
                        TextFormat("%d - %s - %s - %s", historicos[i].id_registro, historicos[i].data,
                                    historicos[i].tipo_evento, historicos[i].descricao));
}
        }

        EndDrawing();
    }

    if (!salvarBrinquedos(brinquedos, quantidade, ARQ_BRINQUEDOS)) printf("Erro ao salvar brinquedos\n");
    if (!salvarHistorico(historicos, quantidadehistorico, ARQ_HISTORICO)) printf("Erro ao salvar historico\n");
    if (!salvarEmprestimos(emprestimos, quantidadeemprestimos, ARQ_EMPRESTIMOS)) printf("Erro ao salvar emprestimos\n");
    if (!salvarPropostas(propostas, quantidadepropostas, ARQ_PROPOSTAS)) printf("Erro ao salvar propostas\n");
    if (!salvarPais(pais, quantidadepais, ARQ_PAIS)) printf("Erro ao salvar pais\n");

    desalocarVetorEmprestimos(emprestimos);
    desalocarVetorPropostas(propostas);
    desalocarVetorPais(pais);
    desalocarVetorBrinquedos(brinquedos);
    desalocarVetorHistorico(historicos);
    CloseWindow();
}