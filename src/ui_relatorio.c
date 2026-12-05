#include "ui_relatorio.h"
#include "caminhos_dados.h"
#include "entrada.h"
#include "historico.h"
#include "menu.h"
#include "ordenacao.h"
#include "pedido.h"
#include "relatorio.h"
#include "tipos.h"
#include "utils.h"

#include <stdlib.h>
#include <stdio.h>

static void exibir_resultado_comparacao(Criterio c, const EstatisticasOrdenacao *ptr_status_insert, 
    const EstatisticasOrdenacao *ptr_status_merge) 
{
    if (ptr_status_insert == NULL) {
        fprintf(stderr, "[ERRO] %s: estatísticas do Insertion Sort inválidas.\n", __func__);
        return;
    }
    if (ptr_status_merge == NULL) {
        fprintf(stderr, "[ERRO] %s: estatísticas do Merge Sort inválidas.\n", __func__);
        return;
    }

    const char *vet_criterios[] = {
        [POR_VALOR] = "Por Valor",
        [POR_RASTREIO] = "Por Rastreio"
    };
    size_t num_criteiros = sizeof(vet_criterios) / sizeof(char*);
    const char *criterio = ((size_t)c < num_criteiros)? vet_criterios[c] : "Desconhecido";

    puts(LINHA_PADRAO);
    printf("          Critério: %s\n", criterio);
    imprimir_estatisticas(ptr_status_insert, "Insertion Sort");
    imprimir_estatisticas(ptr_status_merge, "Merge Sort");
}

static int solicitar_criterio(Criterio *c, ErroEntrada *erro) {
    puts(LINHA_PADRAO);
    printf("Critério a ser utilizado:\n");
    printf("1 - Por Código de Rastreio\n");
    printf("2 - Por Valor\n");
    exibir_prompt();

    int c_lido;
    if (!ler_int(&c_lido, erro)) return 0;
    switch (c_lido) {
        case 1: *c = POR_RASTREIO; return 1;
        case 2: *c = POR_VALOR;    return 1;
        default:
            if (erro != NULL) *erro = ENTRADA_INVALIDA;
            return 0;
    }
}

static void acao_comparar_algoritmos(struct Sistema *s) {
    if(s->historico->tamanho == 0 || s->historico->inicio == NULL) {
        fprintf(stderr, "[AVISO] Histórico vazio. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    Criterio c;
    ErroEntrada erro = ENTRADA_OK;
    EstatisticasOrdenacao status_insert = {0};
    EstatisticasOrdenacao status_merge = {0};
    if (!solicitar_criterio(&c, &erro)) {
        if (erro == ENTRADA_FIM) return;
        fprintf(stderr, "[AVISO] Critério inválido. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    size_t tam;
    Pedido *vet_pedidos = historico_copiar(s->historico, &tam);
    if (vet_pedidos == NULL) {
        fprintf(stderr, "[ERRO] Falha ao alocar memória para cópia de histórico\n");
        pausar(PAUSA_PADRAO);
        return;
    }

    comparar_ordenacoes(vet_pedidos, tam, c, &status_insert, &status_merge);
    exibir_resultado_comparacao(c,&status_insert, &status_merge);
    free(vet_pedidos);
}

static void acao_relatorio_ordenado(struct Sistema *s) {
    int paginado = 0;

    if (s->historico->tamanho == 0 || s->historico->inicio == NULL) {
        fprintf(stderr, "[AVISO] Histórico vazio. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    Criterio c;
    ErroEntrada erro = ENTRADA_OK;
    if (!solicitar_criterio(&c, &erro)) {
        if (erro == ENTRADA_FIM) return;
        fprintf(stderr, "[AVISO] Critério inválido. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    size_t tam = 0;
    Pedido *vet_pedidos = gerar_relatorio_ordenado(s->historico, c, &tam);
    if (vet_pedidos == NULL) {
        fprintf(stderr, "[ERRO] Falha ao gerar relatório ordenado\n");
        pausar(PAUSA_PADRAO);
        return;
    }

    if (tam > 30) {
        printf("[AVISO] Iniciando a gravação do arquivo '%s'...\n", ARQ_RELATORIO);
        FILE *arquivo = fopen(ARQ_RELATORIO, "w");

        if (arquivo == NULL) {
            fprintf(stderr, "[ERRO] Falha ao criar o arquivo '%s': ", ARQ_RELATORIO);
            perror("");
            goto fim;
        }

        imprimir_cabecalho_pedidos_arquivo(arquivo);
        for (size_t i = 0; i < tam; i++) {
            imprimir_pedido_arquivo(arquivo, &vet_pedidos[i]);
        }

        int falhou = ferror(arquivo) != 0;
        if (fclose(arquivo) != 0) falhou = 1;

        if (falhou) {
            fprintf(stderr, "[ERRO] Falha ao gravar o arquivo '%s': ", ARQ_RELATORIO);
            perror("");
            goto fim;
        }

        printf("[OK] %zu pedidos do relatório gravados em '%s'.\n", tam, ARQ_RELATORIO);
        paginado = paginar_arquivo(ARQ_RELATORIO);
    } else {
        puts(LINHA_PADRAO);
        imprimir_cabecalho_pedidos();
        for (size_t i = 0; i < tam; i++) {
            imprimir_pedido(&vet_pedidos[i]);
        }
        puts(LINHA_PADRAO);
    }

    fim:
    free(vet_pedidos);
    if (!paginado) pausar(PAUSA_PADRAO);
}

static int sistema_tem_dados(const struct Sistema *s) {
    if (s->pontos != NULL) return 1;
    if (s->fila.tamanho > 0) return 1;
    if (s->historico != NULL && s->historico->tamanho > 0) return 1;
    return 0;
}

static int executar_benchmark_rodada(struct Sistema *s, size_t qtd) {
    ErroSistema erro_sistema = SIS_OK;
    if (!sistema_carga_teste(s, qtd, qtd, &erro_sistema)) {
        fprintf(stderr, "[ERRO] Falha ao carregar %zu dados de teste: ", qtd);
        avisar_erro_sistema(erro_sistema);
        return 0;
    }

    size_t tam = 0;
    Pedido *vet_pedidos = historico_copiar(s->historico, &tam);
    if (vet_pedidos == NULL) {
        fprintf(stderr, "[ERRO] Falha ao copiar histórico para benchmark (%zu dados).\n", qtd);
        return 0;
    }

    const Criterio criterios[] = { POR_RASTREIO, POR_VALOR };
    for (size_t i = 0; i < NUM_ITENS(criterios); i++) {
        EstatisticasOrdenacao status_insert = {0};
        EstatisticasOrdenacao status_merge = {0};
        comparar_ordenacoes(vet_pedidos, tam, criterios[i], &status_insert, &status_merge);
        exibir_resultado_comparacao(criterios[i], &status_insert, &status_merge);
    }

    free(vet_pedidos);
    return 1;
}

int executar_benchmark(struct Sistema *s) {
    if (s == NULL) {
        fprintf(stderr, "[ERRO] Sistema inválido para benchmark.\n");
        return 0;
    }

    const size_t quantidades[] = { 100, 1000, 10000 };
    for (size_t i = 0; i < NUM_ITENS(quantidades); i++) {
        size_t qtd = quantidades[i];
        puts(LINHA_PADRAO);
        printf("Benchmark com %zu dados de teste\n", qtd);
        puts(LINHA_PADRAO);

        if (!executar_benchmark_rodada(s, qtd)) return 0;

        /* Descarta os dados antes da próxima rodada/fim. */
        sistema_encerrar(s);
        ErroSistema erro = SIS_OK;
        if (!sistema_iniciar(s, &erro)) {
            avisar_erro_sistema(erro);
            return 0;
        }
    }

    return 1;
}

static int confirmar_substituicao(ErroEntrada *erro) {
    char resposta[8];

    fprintf(stderr, "[AVISO] A carga apagará todos os dados atuais. ");
    printf("Confirmar? (S/N): ");
    if (!ler_string(resposta, sizeof resposta, erro)) return 0;

    return resposta[0] == 's' || resposta[0] == 'S';
}

static int solicitar_quantidade_carga(size_t *qtd, ErroEntrada *erro) {
    puts(LINHA_PADRAO);
    printf("Quantidade de pontos e pedidos:\n");
    printf("1 - 100\n");
    printf("2 - 1.000\n");
    printf("3 - 10.000\n");
    exibir_prompt();

    int opcao;
    if (!ler_int(&opcao, erro)) return 0;

    switch (opcao) {
        case 1: *qtd = 100;   return 1;
        case 2: *qtd = 1000;  return 1;
        case 3: *qtd = 10000; return 1;
        default:
            if (erro != NULL) *erro = ENTRADA_INVALIDA;
            return 0;
    }
}

static void acao_carga_teste(struct Sistema *s) {
    ErroEntrada erro = ENTRADA_OK;

    if (sistema_tem_dados(s) && !confirmar_substituicao(&erro)) {
        if (erro == ENTRADA_FIM) return;
        fprintf(stderr, "[AVISO] Operação cancelada. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    size_t qtd;
    if (!solicitar_quantidade_carga(&qtd, &erro)) {
        if (erro == ENTRADA_FIM) return;
        fprintf(stderr, "[AVISO] Quantidade inválida. ");
        pausar(PAUSA_PADRAO);
        return;
    }

    ErroSistema erro_sistema = SIS_OK;
    if (!sistema_carga_teste(s, qtd, qtd, &erro_sistema)) {
        avisar_erro_sistema(erro_sistema);
        if (erro_sistema != SIS_ARGUMENTO_INVALIDO &&
            erro_sistema != SIS_OVERFLOW) {
            fprintf(stderr, "Os dados anteriores foram descartados. ");
        }
        pausar(PAUSA_PADRAO);
        return;
    }

    puts(LINHA_PADRAO);
    printf("[OK] Carga gerada: %zu pontos, %zu pedidos pendentes e "
        "%zu despachados.\n", qtd, s->fila.tamanho, s->historico->tamanho);
    puts(LINHA_PADRAO);
    pausar(PAUSA_PADRAO);
}

static const ItemMenu ITENS_RELATORIOS[] = {
    { "Relatório ordenado",                acao_relatorio_ordenado },
    { "Comparar algoritmos de ordenação",  acao_comparar_algoritmos},
    { "Carga inicial automatizada",        acao_carga_teste }
};

void menu_relatorios(struct Sistema *s) {
    executar_menu("Módulo 4 - Relatórios", ITENS_RELATORIOS,
        NUM_ITENS(ITENS_RELATORIOS), s);
}
