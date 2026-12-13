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
    testar("Solicitar emprestado",solicitarEmprestimo(&b,&interessado,&dono,&p)==0);
    b.situacao=disponivel;
    const char *nomes[]={"Datas crescentes","Datas invertidas","Mesmo dia turnos crescentes","Mesmo dia turnos invertidos","Mesmo dia mesmo turno","Data inexistente","Turno indefinido","Horario habitual indisponivel permitido"};
    const char *ret[]={"2026-12-12","2026-12-13","2026-12-12","2026-12-12","2026-12-12","2026-02-30","2026-12-12","2026-12-12"};
    const char *dev[]={"2026-12-13","2026-12-12","2026-12-12","2026-12-12","2026-12-12","2026-03-03","2026-12-13","2026-12-13"};
    int tr[]={manha,manha,manha,tarde,manha,manha,indefinido,manha};
    int td[]={manha,manha,tarde,manha,manha,tarde,manha,manha};
    int esperado[]={1,0,1,0,0,0,0,1};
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

    // Negociacao e reservas: cada proposta tem um ID distinto.
    proposta reservas[3] = {0};
    emprestimo loans[2] = {0};
    b.situacao = disponivel;
    inicializarProposta(&b,&interessado,&dono,&p);
    p.id_proposta=10;
    strcpy(p.retirada_data,"2026-12-14"); strcpy(p.devolucao_data,"2026-12-16");
    strcpy(p.retirada_endereco,"A"); strcpy(p.devolucao_endereco,"B");
    p.turno_retirada=manha; p.turno_devolucao=tarde;
    testar("Finalizar proposta",finalizarSolicitacao(&p,&b,&interessado,&dono)==0);
    testar("Aceitar propria proposta proibido",aceitarProposta(&p,&b,&dono,&interessado,NULL,0,NULL,0,2)!=0 && p.situacao==pendente);
    testar("Vetor de propostas invalido",aceitarProposta(&p,&b,&dono,&interessado,NULL,1,NULL,0,1)!=0);
    testar("Vetor de emprestimos invalido",aceitarProposta(&p,&b,&dono,&interessado,NULL,0,NULL,1,1)!=0);
    testar("Aceitar proposta",aceitarProposta(&p,&b,&dono,&interessado,NULL,0,NULL,0,1)==0 && p.situacao==aceita && b.situacao==reservado);
    reservas[0]=p;
    proposta nova=p; nova.id_proposta=11; nova.situacao=pendente;
    testar("Reserva sobreposta",verificarConflitoReserva(&nova,reservas,1,NULL,0)==1);
    testar("Aceite conflitante rejeitado",aceitarProposta(&nova,&b,&dono,&interessado,reservas,1,NULL,0,1)!=0 && nova.situacao==pendente);
    strcpy(nova.retirada_data,"2026-12-16"); nova.turno_retirada=tarde;
    strcpy(nova.devolucao_data,"2026-12-19");
    testar("Mesmo turno de fronteira conflita",verificarConflitoReserva(&nova,reservas,1,NULL,0)==1);
    nova.turno_retirada=noite;
    testar("Turno posterior sem conflito",verificarConflitoReserva(&nova,reservas,1,NULL,0)==0);
    testar("Segunda reserva aceita",aceitarProposta(&nova,&b,&dono,&interessado,reservas,1,NULL,0,1)==0);
    reservas[1]=nova;
    proposta negociada=p; negociada.id_proposta=12; negociada.situacao=pendente;
    proposta alterada=negociada; strcpy(alterada.devolucao_data,"2026-12-17");
    testar("Contraproposta pelo mesmo remetente proibida",contraproposta(&negociada,alterada,&b,&interessado,&dono,2)!=0);
    testar("Contraproposta valida",contraproposta(&negociada,alterada,&b,&interessado,&dono,1)==0 && negociada.id_proposta==12 && negociada.id_ultimo_remetente==1 && strcmp(negociada.devolucao_data,"2026-12-17")==0);
    testar("Recusa pelo ultimo remetente proibida",recusarProposta(&negociada,&b,&dono,&interessado,NULL,0,1)!=0);
    testar("Recusa vetor invalido",recusarProposta(&negociada,&b,&dono,&interessado,NULL,1,2)!=0);
    testar("Recusa valida preserva reserva",recusarProposta(&negociada,&b,&dono,&interessado,NULL,0,2)==0 && negociada.situacao==recusada && b.situacao==reservado);
    testar("Retirada por interessado proibida",efetivarEmprestimo(&loans[0],&p,&b,NULL,0,"2026-12-14",2)!=0);
    testar("Retirada antes da reserva proibida",efetivarEmprestimo(&loans[0],&p,&b,NULL,0,"2026-12-13",1)!=0);
    testar("Retirada vetor invalido",efetivarEmprestimo(&loans[0],&p,&b,NULL,1,"2026-12-14",1)!=0);
    testar("Retirada valida",efetivarEmprestimo(&loans[0],&p,&b,NULL,0,"2026-12-14",1)==0 && loans[0].situacao==ativo && b.situacao==emprestado);
    testar("Outra retirada com brinquedo emprestado proibida",efetivarEmprestimo(&loans[1],&nova,&b,loans,1,"2026-12-17",1)!=0);
    testar("Reserva ativa nao encerrada",reservaEncerrada(10,loans,1)==0);
    testar("Devolucao por interessado proibida",finalizaEmprestimo(&loans[0],&b,2,"2026-12-19",reservas,2,loans,1)!=0);
    testar("Devolucao vetor invalido",finalizaEmprestimo(&loans[0],&b,1,"2026-12-19",NULL,2,loans,1)!=0);
    testar("Devolucao anterior a retirada proibida",finalizaEmprestimo(&loans[0],&b,1,"2026-12-13",reservas,2,loans,1)!=0 && loans[0].situacao==ativo);
    testar("Devolucao com atraso e outra reserva",finalizaEmprestimo(&loans[0],&b,1,"2026-12-19",reservas,2,loans,1)==0 && loans[0].dias_atraso==3 && loans[0].valor_cobranca==15 && b.situacao==reservado);
    testar("Reserva encerrada",reservaEncerrada(10,loans,1)==1);
    testar("Reserva encerrada nao conflita",verificarConflitoReserva(&p,reservas,1,loans,1)==0);
    testar("Proposta nao gera segundo emprestimo",efetivarEmprestimo(&loans[1],&p,&b,loans,1,"2026-12-14",1)!=0);
    testar("Segunda retirada",efetivarEmprestimo(&loans[1],&nova,&b,loans,1,"2026-12-19",1)==0);
    testar("Devolucao sem atraso",finalizaEmprestimo(&loans[1],&b,1,"2026-12-19",reservas,2,loans,2)==0 && loans[1].valor_cobranca==0 && b.situacao==disponivel);
    testar("Atraso entre meses",calcularDiasAtraso("2026-12-31","2027-01-02")==2);
    testar("Atraso data invalida",calcularDiasAtraso("2026-02-30","2026-03-02")==-1);
    testar("Devolucao antecipada sem multa",calcularDiasAtraso("2026-12-19","2026-12-18")==0);
    testar("Cobranca negativa invalida",calcularCobranca(-1)==-1);
    reservas[2]=negociada; reservas[2].situacao=pendente;
    atualizarSituacaoBrinquedo(&b,reservas,3,loans,2);
    testar("Situacao com proposta pendente",b.situacao==negociacao);
    historico h;
    inicializarHistorico(&h,"2026-12-19","Devolucao","Brinquedo devolvido");
    testar("Inicializar historico",h.id_registro==-1 && strcmp(h.data,"2026-12-19")==0 && strcmp(h.tipo_evento,"Devolucao")==0 && strcmp(h.descricao,"Brinquedo devolvido")==0);
    printf("\n%d/%d passaram; %d falhas.\n",total-falhas,total,falhas);
    return falhas!=0;
}