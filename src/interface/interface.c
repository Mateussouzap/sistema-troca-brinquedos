#define RAYGUI_IMPLEMENTATION
#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include "dados.h"
#include<string.h>
#include <time.h>
    typedef enum {
        telamenu,
        telacadastro,
        telalistagem,
        telahistorico,
        telalogin
    } telaAtual;

void executarInterface(void){
    
    
    
    int matriz[LINHAS][COLUNAS] = {0};
    int yinicial = 190,alturacelula = 40,larguracelula = 80,xinicial = 120;
    struct tm *tempo;
    char busca[50] = "";
    char nome[50] = "";
    char link_fotos[100] = "";
    char condicao[50] = "";
    char data[11] = "";
    char descricao[150] = "";
    int caixaAtiva = 0;
    int quantidade = 0,capacidade = 20,quantidadecheck, quantidadehistorico = 0, capacidadehistorico = 20,quantidadehistoricocheck,quantidadeemprestimos = 0, capacidadeemprestimos = 20,quantidadeemprestimoscheck,quantidadepropostas = 0, capacidadepropostas = 20,quantidadepropostascheck;
    int proximoidbrinquedo = 1, proximoidhistorico = 1, proximoidemprestimo = 1, proximoidproposta = 1;
    int idpaiatual = 1;
    int quantidadepais = 0, capacidadepais = 10;
    
    
    telaAtual tela = telalogin;
    brinquedo * brinquedos = alocarVetorBrinquedos(capacidade);

    if (brinquedos == NULL) {
        printf("Erro na alocação");
        return;
    }
    historico * historicos = alocarVetorHistorico(capacidadehistorico);
    if (historicos == NULL) {
        printf("Erro na alocação");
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

    InitWindow(800, 450, "Sistemas de troca de brinquedos");
    SetTargetFPS(60);
    
    
    Rectangle caixas[4] = {
    {20, 60, 150, 30},
    {170, 60, 150, 30},
    {320, 60, 150, 30},
    {470, 60, 150, 30}};

    Rectangle caixabusca = {90, 50, 250 , 30};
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
                if (GuiButton((Rectangle){300, 100 + i * 50, 200, 40}, pais[i].nome)) {
                    idpaiatual = pais[i].id_pai;
                    tela = telamenu;
                }
            }
        
        }
        
        else if(tela == telamenu){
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
            int posicaopai = buscarPaiPorId(pais, quantidadepais, idpaiatual);
        if (posicaopai != -1) {
            GuiLabel((Rectangle){20, 20, 400, 24}, TextFormat("Usuario: %s", pais[posicaopai].nome));
        }
        if (GuiButton((Rectangle){600, 20, 150, 30}, "Trocar usuario")) {
            tela = telalogin;
        }
        }

        
        
        else if(tela == telacadastro){          
            GuiLabel((Rectangle){20, 20, 200, 24}, "Cadastro de Brinquedos");
            GuiLabel((Rectangle){20, 40, 150, 20}, "Nome");
            GuiLabel((Rectangle){170, 40, 150, 20}, "Link das fotos");
            GuiLabel((Rectangle){320, 40, 150, 20}, "Condicao");
            GuiLabel((Rectangle){470, 40, 150, 20}, "Descricao");
            clickcaixa = false;
            for (int i=0;i<4;i++){
                if (CheckCollisionPointRec(GetMousePosition(),caixas[i]))
                    clickcaixa = true;
            }
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && clickcaixa == false)
                caixaAtiva = 0;
            if (GuiTextBox((Rectangle)caixas[0], nome, 50, caixaAtiva == 1)) {
                caixaAtiva = 1;
            }
            if (GuiTextBox((Rectangle)caixas[1], link_fotos, 100, caixaAtiva == 2)) {
                caixaAtiva = 2;

            }
            if (GuiTextBox((Rectangle)caixas[2], condicao, 50, caixaAtiva == 3)) {
                caixaAtiva = 3;

            }
            if (GuiTextBox((Rectangle)caixas[3], descricao, 150, caixaAtiva == 4)) {
                caixaAtiva = 4;

            }
            
            if ((GuiButton((Rectangle){20, 90, 200, 30}, "Cadastrar") && nome[0] != '\0' && link_fotos[0] != '\0' && condicao[0] != '\0' && descricao[0] != '\0')) {
                historico novohist = {0};
                brinquedo novo = {0};
                time_t agora = time(NULL);
                tempo = localtime(&agora);
                strftime(data, sizeof(data), "%Y/%m/%d", tempo);
                quantidadehistoricocheck = quantidadehistorico;
                quantidadecheck = quantidade;
                novo.situacao = disponivel;
                novo.id_brinquedo = proximoidbrinquedo;
                novo.id_pai_dono = idpaiatual;
                memcpy(novo.matriz_brinquedo, matriz, sizeof(matriz));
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
                    memset(nome, 0,sizeof(nome));
                    memset(link_fotos, 0,sizeof(link_fotos));
                    memset(condicao, 0,sizeof(condicao));
                    memset(descricao, 0,sizeof(descricao));
                    memset(matriz, 0,sizeof(matriz));

                }  
                if (quantidadehistoricocheck < quantidadehistorico) {
                    proximoidhistorico++;
                }
            }
            for(int i=0;i<LINHAS;i++){
                for(int j=0;j<COLUNAS;j++){
                    if(GuiButton((Rectangle){xinicial + j * larguracelula, yinicial + i * alturacelula,larguracelula,alturacelula},TextFormat("%d",matriz[i][j]))){
                        matriz[i][j] = !matriz[i][j];
                           
                    }
                }
            }
            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
                caixaAtiva = 0;
            }
    }
        else if(tela == telalistagem){
            GuiLabel((Rectangle){20, 20, 200, 24}, "Brinquedos cadastrados");
            GuiLabel((Rectangle){20, 50, 70, 30}, "Buscar:");

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
                !CheckCollisionPointRec(GetMousePosition(), caixabusca))
                caixaAtiva = 0;

            if (GuiTextBox(caixabusca, busca, 50, caixaAtiva == 5)) {
                caixaAtiva = 5;
}
            int linha = 0;
           for(int i=0;i<quantidade;i++){
                const char* situacaoat;
                if(brinquedos[i].situacao == 0) situacaoat = "disponivel";
                else if(brinquedos[i].situacao == 1) situacaoat = "negociacao";
                else if(brinquedos[i].situacao == 2) situacaoat = "emprestado";
                else situacaoat = "desconhecida";
                if(strstr(brinquedos[i].nome,busca) != NULL || strstr(situacaoat,busca) != NULL){
                    GuiLabel((Rectangle){20, 100 + linha * 30,400,24},TextFormat("%d - %s - %s",brinquedos[i].id_brinquedo, brinquedos[i].nome,situacaoat));
                    linha++;
                }
            }
            
            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
        }
    }
        else if(tela == telahistorico){
            GuiLabel((Rectangle){20, 20, 200, 24}, "Historico de brinquedos");
            if (GuiButton((Rectangle){600, 400, 150, 30}, "Voltar")) {
                tela = telamenu;
           }
            for(int i=0;i<quantidadehistorico;i++){
                GuiLabel((Rectangle){20, 100 + i * 30,400,24},TextFormat("%d - %s - %s - %s",historicos[i].id_registro,historicos[i].data,historicos[i].tipo_evento,historicos[i].descricao));
            }
    }
EndDrawing();
    }
    

    

salvarBrinquedos(brinquedos, quantidade, ARQ_BRINQUEDOS);
salvarHistorico(historicos, quantidadehistorico, ARQ_HISTORICO);
salvarEmprestimos(emprestimos, quantidadeemprestimos, ARQ_EMPRESTIMOS);
salvarPropostas(propostas, quantidadepropostas, ARQ_PROPOSTAS);
salvarPais(pais, quantidadepais, ARQ_PAIS);
desalocarVetorEmprestimos(emprestimos);
desalocarVetorPropostas(propostas);
desalocarVetorPais(pais);
desalocarVetorBrinquedos(brinquedos);
desalocarVetorHistorico(historicos);
CloseWindow();
}