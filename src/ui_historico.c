#include "ui_historico.h"
#include "caminhos_dados.h"
#include "entrada.h"
#include "historico.h"
#include "menu.h"
#include "pedido.h"
#include "utils.h"

#include <stdio.h>

static void acao_listar_historico(struct Sistema *s) {
    int paginado = 0;

    if (s->historico->tamanho == 0) {
        fprintf(stderr, "[AVISO] Nenhum pedido despachado. ");
        goto fim;
    }

    if (s->historico->tamanho > 30) {
        printf("[AVISO] Iniciando a gravação do arquivo '%s'...\n", ARQ_HISTORICO);
        FILE *arquivo = fopen(ARQ_HISTORICO, "w");

        if (arquivo == NULL) {
            fprintf(stderr, "[ERRO] Falha ao criar o arquivo '%s': ", ARQ_HISTORICO);
            perror("");
            goto fim;
        }

        historico_listar_arquivo(arquivo, s->historico);

        int falhou = ferror(arquivo) != 0;
        if (fclose(arquivo) != 0) falhou = 1;

        if (falhou) {
            fprintf(stderr, "[ERRO] Falha ao gravar o arquivo '%s': ", ARQ_HISTORICO);
            perror("");
            goto fim;
        }

        printf("[OK] %zu pedidos do histórico gravados em '%s'.\n",
            s->historico->tamanho, ARQ_HISTORICO);
        paginado = paginar_arquivo(ARQ_HISTORICO);
    } else {
        puts(LINHA_PADRAO);
        historico_listar(s->historico);
        puts(LINHA_PADRAO);
    }

    fim:
    if (!paginado) pausar(PAUSA_PADRAO);
}

static void acao_buscar_historico(struct Sistema *s) {
    int codigo;
    ErroEntrada erro = ENTRADA_OK;

    printf("Código de rastreio: ");
    if (!ler_int(&codigo, &erro)) {
        if (erro == ENTRADA_FIM) return;
        avisar_erro_entrada("código de rastreio", erro);
        pausar(PAUSA_PADRAO);
        return;
    }

    const Pedido *pedido = historico_buscar(s->historico, codigo);

    if (pedido == NULL) {
        fprintf(stderr, "[AVISO] Pedido não encontrado no histórico. ");
    } else {
        puts(LINHA_PADRAO);
        imprimir_cabecalho_pedidos();
        imprimir_pedido(pedido);
        puts(LINHA_PADRAO);
    }

    pausar(PAUSA_PADRAO);
}

static const ItemMenu ITENS_HISTORICO[] = {
    { "Consultar histórico completo",        acao_listar_historico },
    { "Buscar pedido por código de rastreio", acao_buscar_historico }
};

void menu_historico(struct Sistema *s) {
    executar_menu("Módulo 3 - Histórico", ITENS_HISTORICO,
        NUM_ITENS(ITENS_HISTORICO), s);
}