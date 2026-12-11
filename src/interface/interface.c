#define RAYGUI_IMPLEMENTATION
#include "raylib.h"
#include "raygui.h"
#include <stdio.h>
#include "dados.h"
#include<string.h>

    typedef enum {
        telamenu,
        telacadastro,
        telalistagem
    } telaAtual;

void executarInterface(void){
    
    char busca[50] = "";
    char nome[50] = "";
    char link_fotos[100] = "";
    char condicao[50] = "";
    char descricao[150] = "";
    int caixaAtiva = 0;
    int quantidade = 0,capacidade = 20,quantidadecheck;
    int proximoId = 1;
    int idpaiatual = 1;
    telaAtual tela = telamenu;
    brinquedo * brinquedos = alocarVetorBrinquedos(capacidade);
    
    if (brinquedos == NULL) {
        printf("Erro na alocação");
        return;
    }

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

        if(tela == telamenu){
            GuiLabel((Rectangle){300, 80, 200, 24}, "Troca de brinquedos");
            if (GuiButton((Rectangle){300, 130, 200, 40}, "Cadastrar brinquedo")) {
            tela = telacadastro;
        }
            if (GuiButton((Rectangle){300, 190, 200, 40}, "Ver brinquedos")) {
            tela = telalistagem;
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
            
            if (GuiButton((Rectangle){20, 90, 200, 30}, "Cadastrar")){
                brinquedo novo = {0};
                quantidadecheck = quantidade;
                novo.situacao = disponivel;
                novo.id_brinquedo = proximoId;
                novo.id_pai_dono = idpaiatual;
                strcpy(novo.nome, nome);
                strcpy(novo.link_fotos, link_fotos);
                strcpy(novo.condicao, condicao);
                strcpy(novo.descricao, descricao);
                cadastrarBrinquedo(&brinquedos, &quantidade, &capacidade, novo);
                if (quantidadecheck < quantidade) {
                    proximoId++;
                    memset(nome, 0,sizeof(nome));
                    memset(link_fotos, 0,sizeof(link_fotos));
                    memset(condicao, 0,sizeof(condicao));
                    memset(descricao, 0,sizeof(descricao));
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
    EndDrawing();
    

    

    
}
desalocarVetorBrinquedos(brinquedos);
CloseWindow();
}