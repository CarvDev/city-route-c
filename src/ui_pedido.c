#include "ui_pedido.h"
#include "bst.h"
#include "caminhos_dados.h"
#include "entrada.h"
#include "heap.h"
#include "historico.h"
#include "menu.h"
#include "pedido.h"
#include "utils.h"

#include <float.h>
#include <math.h>
#include <stdio.h>

static int campo_invalido(ErroEntrada *erro) {
    if (erro != NULL) *erro = ENTRADA_INVALIDA;
    return 0;
}

static int rastreio_em_uso(const struct Sistema *s, int codigo) {
    if (historico_buscar(s->historico, codigo) != NULL) return 1;

    for (size_t i = 0; i < s->fila.tamanho; i++) {
        if (s->fila.dados[i].cod_rastreio == codigo) return 1;
    }
    return 0;
}

static int ler_dados_pedido(struct Sistema *s, Pedido *pedido, ErroEntrada *erro) {
    printf("Código de rastreio: ");
    if (!ler_int(&pedido->cod_rastreio, erro)) {
        avisar_erro_entrada("código de rastreio",
            erro != NULL ? *erro : ENTRADA_INVALIDA);
        return 0;
    }
    if (rastreio_em_uso(s, pedido->cod_rastreio)) {
        fprintf(stderr, "[AVISO] Código de rastreio %d já utilizado em outro pedido. ",
            pedido->cod_rastreio);
        return campo_invalido(erro);
    }

    printf("Prioridade (1 - Expressa, 2 - VIP, 3 - Convencional): ");
    if (!ler_int(&pedido->prioridade, erro)) {
        avisar_erro_entrada("prioridade", erro != NULL ? *erro : ENTRADA_INVALIDA);
        return 0;
    }
    if (pedido->prioridade < 1 || pedido->prioridade > 3) {
        fprintf(stderr, "[AVISO] Prioridade inválida: use 1 (Expressa), "
            "2 (VIP) ou 3 (Convencional). ");
        return campo_invalido(erro);
    }

    printf("ID do destino: ");
    if (!ler_int(&pedido->id_destino, erro)) {
        avisar_erro_entrada("ID do destino", erro != NULL ? *erro : ENTRADA_INVALIDA);
        return 0;
    }
    if (bst_buscar(s->pontos, pedido->id_destino) == NULL) {
        fprintf(stderr, "[AVISO] Destino inexistente: não há ponto cadastrado "
            "com o ID %d. ", pedido->id_destino);
        return campo_invalido(erro);
    }

    double peso;
    printf("Peso (kg): ");
    if (!ler_double(&peso, erro)) {
        avisar_erro_entrada("peso", erro != NULL ? *erro : ENTRADA_INVALIDA);
        return 0;
    }
    if (!isfinite(peso) || peso <= 0) {
        fprintf(stderr, "[AVISO] Peso inválido: informe um valor maior que 0 kg. ");
        return campo_invalido(erro);
    }
    if (peso > FLT_MAX) {
        fprintf(stderr, "[AVISO] Peso fora do intervalo suportado. ");
        return campo_invalido(erro);
    }

    pedido->peso = (float)peso;
    if (pedido->peso <= 0) {
        fprintf(stderr, "[AVISO] Peso inválido: valor muito pequeno para ser representado. ");
        return campo_invalido(erro);
    }

    double valor;
    printf("Valor (R$): ");
    if (!ler_double(&valor, erro)) {
        avisar_erro_entrada("valor", erro != NULL ? *erro : ENTRADA_INVALIDA);
        return 0;
    }
    if (!isfinite(valor) || valor < 0) {
        fprintf(stderr, "[AVISO] Valor inválido: informe um valor maior ou igual a 0. ");
        return campo_invalido(erro);
    }
    if (valor > FLT_MAX) {
        fprintf(stderr, "[AVISO] Valor fora do intervalo suportado. ");
        return campo_invalido(erro);
    }

    pedido->valor = (float)valor;
    return 1;
}

static void acao_inserir_pedido(struct Sistema *s) {
    Pedido pedido = {0};
    ErroEntrada erro_entrada = ENTRADA_OK;
    ErroSistema erro_sistema = SIS_OK;

    if (!ler_dados_pedido(s, &pedido, &erro_entrada)) {
        if (erro_entrada == ENTRADA_FIM) return;
    } else if (!sistema_inserir_pedido(s, pedido, &erro_sistema)) {
        avisar_erro_sistema(erro_sistema);
    } else {
        puts("[OK] Pedido inserido com sucesso.");
    }

    pausar(PAUSA_PADRAO);
}

static void acao_consultar_proximo(struct Sistema *s) {
    const Pedido *pedido = heap_proximo(&s->fila);

    if (pedido == NULL) {
        fprintf(stderr, "[AVISO] Nenhum pedido pendente. ");
    } else {
        imprimir_cabecalho_pedidos();
        imprimir_pedido(pedido);
    }

    pausar(PAUSA_PADRAO);
}

static void acao_despachar_pedido(struct Sistema *s) {
    Pedido pedido;
    ErroSistema erro = SIS_OK;

    if (!sistema_despachar(s, &pedido, &erro)) {
        avisar_erro_sistema(erro);
        if (erro != SIS_SEM_PEDIDOS) {
            fprintf(stderr, "O pedido continua pendente. ");
        }
    } else {
        printf("[OK] Pedido %d despachado e registrado no histórico.\n",
            pedido.cod_rastreio);
    }

    pausar(PAUSA_PADRAO);
}

static void acao_listar_pendentes(struct Sistema *s) {
    int paginado = 0;

    if (s->fila.tamanho == 0) {
        fprintf(stderr, "[AVISO] Nenhum pedido pendente. ");
        goto fim;
    }
    
    if (s->fila.tamanho > 30) {
        printf("[AVISO] Iniciando a gravação do arquivo '%s'...\n", ARQ_PEDIDOS);
        FILE *arquivo = fopen(ARQ_PEDIDOS, "w");

        if (arquivo == NULL) {
            fprintf(stderr, "[ERRO] Falha ao criar o arquivo '%s': ", ARQ_PEDIDOS);
            perror("");
            goto fim;
        }

        imprimir_cabecalho_pedidos_arquivo(arquivo);
        for (size_t i = 0; i < s->fila.tamanho; i++) {
            imprimir_pedido_arquivo(arquivo, &s->fila.dados[i]);
        }

        int falhou = ferror(arquivo) != 0;
        if (fclose(arquivo) != 0) falhou = 1;

        if (falhou) {
            fprintf(stderr, "[ERRO] Falha ao gravar o arquivo '%s': ", ARQ_PEDIDOS);
            perror("");
            goto fim;
        }

        printf("[OK] %zu pedidos pendentes gravados em '%s'.\n", s->fila.tamanho,
            ARQ_PEDIDOS);
        paginado = paginar_arquivo(ARQ_PEDIDOS);
    } else {
        imprimir_cabecalho_pedidos();
        for (size_t i = 0; i < s->fila.tamanho; i++) {
            imprimir_pedido(&s->fila.dados[i]);
        }
    }

    fim:
    if (!paginado) pausar(PAUSA_PADRAO);
}

static const ItemMenu ITENS_PEDIDOS[] = {
    { "Inserir pedido",           acao_inserir_pedido },
    { "Consultar próximo pedido", acao_consultar_proximo },
    { "Processar despacho",       acao_despachar_pedido },
    { "Exibir pedidos pendentes", acao_listar_pendentes }
};

void menu_pedidos(struct Sistema *s) {
    executar_menu("Módulo 2 - Pedidos", ITENS_PEDIDOS,
        NUM_ITENS(ITENS_PEDIDOS), s);
}