#include <stdio.h>
#include <string.h>
#include "negocios.h"

int total = 0, falhas = 0;
void testar(const char *nome, int passou) {
    total++;
    printf("\n%s: %s\n", nome, passou ? "OK" : "FALHOU");
    if (!passou) falhas++;
}

int main(void) {
    pai dono = {.id_pai = 1}, interessado = {.id_pai = 2};
    brinquedo b;
    proposta p;
    inicializarDisponibilidade(dono.matriz_pai, 0);
    int ok = 1;
    for (int i=0;i<LINHAS;i++) for(int j=0;j<COLUNAS;j++)
        if(dono.matriz_pai[i][j]!=0) ok=0;
    testar("Inicializacao zero",ok);
    inicializarBrinquedo(&b,&dono);
    b.id_brinquedo=1;
    ok=1;
    for(int i=0;i<LINHAS;i++) for(int j=0;j<COLUNAS;j++)
        if(b.matriz_disponibilidade_b[i][j]!=1) ok=0;
    testar("Brinquedo independente",ok);
    inicializarDisponibilidade(interessado.matriz_pai,1);
    testar("Sem compatibilidade", verificarDisponibilidade(b.matriz_disponibilidade_b,dono.matriz_pai,interessado.matriz_pai)==1);
    liberarPeriodo(dono.matriz_pai,0,6);
    testar("Liberacao",dono.matriz_pai[0][6]==1);
    testar("Com compatibilidade", verificarDisponibilidade(b.matriz_disponibilidade_b,dono.matriz_pai,interessado.matriz_pai)==0);
    bloquearPeriodo(dono.matriz_pai,0,6);
    testar("Bloqueio",dono.matriz_pai[0][6]==0);
    bloquearPeriodo(dono.matriz_pai,-1,7);
    liberarPeriodo(dono.matriz_pai,3,-1);
    testar("Indices invalidos preservam matriz",dono.matriz_pai[0][6]==0);
    testar("Sabado",obterDiaSemana("2026-12-12")==6);
    testar("Domingo",obterDiaSemana("2026-12-13")==0);
    testar("Fevereiro invalido",obterDiaSemana("2026-02-30")==-1);
    testar("Ano bissexto",obterDiaSemana("2024-02-29")==4);
    testar("Texto invalido",obterDiaSemana("abc")==-1);
    testar("Formato nao padronizado",obterDiaSemana("2026-1-2")==-1);
    inicializarDisponibilidade(dono.matriz_pai,1);
    testar("Solicitar disponivel",solicitarEmprestimo(&b,&interessado,&dono,&p)==0 && p.situacao==rascunho);
    b.situacao=negociacao;
    testar("Solicitar em negociacao",solicitarEmprestimo(&b,&interessado,&dono,&p)==0);
    b.situacao=emprestado;
    testar("Rejeitar emprestado",solicitarEmprestimo(&b,&interessado,&dono,&p)==5);
    b.situacao=disponivel;
    const char *nomes[]={"Datas crescentes","Datas invertidas","Mesmo dia turnos crescentes","Mesmo dia turnos invertidos","Mesmo dia mesmo turno","Data inexistente","Turno indefinido","Horario indisponivel"};
    const char *ret[]={"2026-12-12","2026-12-13","2026-12-12","2026-12-12","2026-12-12","2026-02-30","2026-12-12","2026-12-12"};
    const char *dev[]={"2026-12-13","2026-12-12","2026-12-12","2026-12-12","2026-12-12","2026-03-03","2026-12-13","2026-12-13"};
    int tr[]={manha,manha,manha,tarde,manha,manha,indefinido,manha};
    int td[]={manha,manha,tarde,manha,manha,tarde,manha,manha};
    int esperado[]={1,0,1,0,0,0,0,0};
    for(int i=0;i<8;i++) {
        b.situacao=disponivel;
        inicializarProposta(&b,&interessado,&dono,&p);
        strcpy(p.retirada_data,ret[i]); strcpy(p.devolucao_data,dev[i]);
        strcpy(p.retirada_endereco,"Local A"); strcpy(p.devolucao_endereco,"Local B");
        p.turno_retirada=tr[i]; p.turno_devolucao=td[i];
        if(i==7) bloquearPeriodo(dono.matriz_pai,manha,6);
        int r=finalizarSolicitacao(&p,&b,&interessado,&dono);
        testar(nomes[i],esperado[i] ? r==0 && p.situacao==pendente && b.situacao==negociacao : r!=0 && p.situacao==rascunho && b.situacao==disponivel);
    }
    printf("\n%d/%d passaram; %d falhas.\n",total-falhas,total,falhas);
    return falhas!=0;
}