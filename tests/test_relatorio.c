#include "relatorio.h"
#include "historico.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ========================================================================
 * Utilitários
 * ===================================================================== */

static Pedido criar_pedido(int cod, float valor) {
    Pedido p = {0};
    p.cod_rastreio = cod;
    p.prioridade = 1 + (cod % 3);
    p.ordem_chegada = (unsigned long)cod;
    p.peso = 1.0f;
    p.id_destino = 3;
    p.valor = valor;
    return p;
}

static int pedidos_iguais(const Pedido *a, const Pedido *b) {
    return memcmp(a, b, sizeof(Pedido)) == 0;
}

/* Monta um histórico com os pares (código, valor) informados */
static Historico *montar_historico(const int *cods, const float *valores, size_t n) {
    Historico *h = historico_inicializar();
    assert(h != NULL);
    for (size_t i = 0; i < n; i++) {
        assert(historico_registrar(h, criar_pedido(cods[i], valores[i])) == 1);
    }
    return h;
}

/* ========================================================================
 * Relatórios
 * ===================================================================== */

/* 1. get_funcao_cmp: critérios válidos e inválidos */
static void test_get_funcao_cmp(void) {
    FuncaoCompara por_rastreio = get_funcao_cmp(POR_RASTREIO);
    FuncaoCompara por_valor = get_funcao_cmp(POR_VALOR);

    assert(por_rastreio != NULL);
    assert(por_valor != NULL);
    assert(por_rastreio != por_valor);
    assert(get_funcao_cmp((Criterio)99) == NULL);
    assert(get_funcao_cmp((Criterio)-1) == NULL);

    /* Comportamento das funções devolvidas */
    Pedido a = criar_pedido(10, 50.0f);
    Pedido b = criar_pedido(20, 25.0f);

    assert(por_rastreio(&a, &b) < 0);   /* 10 < 20 */
    assert(por_rastreio(&b, &a) > 0);
    assert(por_rastreio(&a, &a) == 0);

    assert(por_valor(&a, &b) > 0);      /* 50 > 25 */
    assert(por_valor(&b, &a) < 0);
    assert(por_valor(&a, &a) == 0);

    printf("[OK] Teste 1: get_funcao_cmp\n");
}

/* 2. Relatório por rastreio: ordena sem alterar o histórico */
static void test_relatorio_por_rastreio(void) {
    int cods[] = {50, 10, 40, 20, 30};
    float valores[] = {5.0f, 1.0f, 4.0f, 2.0f, 3.0f};
    Historico *h = montar_historico(cods, valores, 5);

    size_t tam = 0;
    Pedido *rel = gerar_relatorio_ordenado(h, POR_RASTREIO, &tam);
    assert(rel != NULL);
    assert(tam == 5);
    for (size_t i = 0; i < tam; i++) {
        assert(rel[i].cod_rastreio == (int)(i + 1) * 10);
    }

    /* RF11: o histórico original permanece na ordem de despacho */
    const NoHistorico *no = h->inicio;
    for (size_t i = 0; i < 5; i++, no = no->prox) {
        assert(no->pedido.cod_rastreio == cods[i]);
    }
    assert(h->tamanho == 5);

    free(rel);
    historico_liberar(h);
    printf("[OK] Teste 2: Relatório por rastreio (histórico intacto)\n");
}

/* 3. Relatório por valor, com valores repetidos (estável) */
static void test_relatorio_por_valor(void) {
    int cods[] = {1, 2, 3, 4, 5, 6};
    float valores[] = {30.5f, 10.0f, 30.5f, 5.25f, 10.0f, 99.99f};
    Historico *h = montar_historico(cods, valores, 6);

    size_t tam = 0;
    Pedido *rel = gerar_relatorio_ordenado(h, POR_VALOR, &tam);
    assert(rel != NULL);
    assert(tam == 6);

    for (size_t i = 1; i < tam; i++) {
        assert(rel[i - 1].valor <= rel[i].valor);
    }

    /* Empates mantêm a ordem de despacho: 2 antes de 5, e 1 antes de 3 */
    int esperado[] = {4, 2, 5, 1, 3, 6};
    for (size_t i = 0; i < tam; i++) {
        assert(rel[i].cod_rastreio == esperado[i]);
    }

    free(rel);
    historico_liberar(h);
    printf("[OK] Teste 3: Relatório por valor (empates estáveis)\n");
}

/* 4. O relatório é uma cópia independente e preserva todos os pedidos */
static void test_relatorio_e_copia(void) {
    int cods[] = {3, 1, 2};
    float valores[] = {30.0f, 10.0f, 20.0f};
    Historico *h = montar_historico(cods, valores, 3);

    size_t tam = 0;
    Pedido *rel = gerar_relatorio_ordenado(h, POR_RASTREIO, &tam);
    assert(rel != NULL && tam == 3);

    /* Cada pedido do relatório existe, idêntico, no histórico */
    for (size_t i = 0; i < tam; i++) {
        const Pedido *orig = historico_buscar(h, rel[i].cod_rastreio);
        assert(orig != NULL);
        assert(pedidos_iguais(orig, &rel[i]));
        assert(orig != &rel[i]);
    }

    /* Alterar o relatório não afeta o histórico */
    rel[0].valor = -1.0f;
    assert(historico_buscar(h, 1)->valor == 10.0f);

    free(rel);
    historico_liberar(h);
    printf("[OK] Teste 4: Relatório é cópia independente\n");
}

/* 5. Relatório com um único pedido */
static void test_relatorio_unitario(void) {
    int cods[] = {77};
    float valores[] = {12.5f};
    Historico *h = montar_historico(cods, valores, 1);

    size_t tam = 0;
    Pedido *rel = gerar_relatorio_ordenado(h, POR_VALOR, &tam);
    assert(rel != NULL);
    assert(tam == 1);
    assert(rel[0].cod_rastreio == 77);

    free(rel);
    historico_liberar(h);
    printf("[OK] Teste 5: Relatório com um pedido\n");
}

/* 6. Relatório com entradas inválidas devolve NULL */
static void test_relatorio_invalido(void) {
    size_t tam = 0;
    Historico *vazio = historico_inicializar();
    int cods[] = {1, 2};
    float valores[] = {1.0f, 2.0f};
    Historico *h = montar_historico(cods, valores, 2);

    assert(gerar_relatorio_ordenado(NULL, POR_RASTREIO, &tam) == NULL);
    assert(gerar_relatorio_ordenado(vazio, POR_RASTREIO, &tam) == NULL);
    assert(gerar_relatorio_ordenado(h, POR_RASTREIO, NULL) == NULL);
    assert(gerar_relatorio_ordenado(h, (Criterio)99, &tam) == NULL);

    historico_liberar(vazio);
    historico_liberar(h);
    printf("[OK] Teste 6: Relatório com entradas inválidas\n");
}

/* 7. comparar_ordenacoes: caso normal */
static void test_comparar_normal(void) {
    enum { N = 200 };
    Pedido base[N], copia[N];
    for (int i = 0; i < N; i++) {
        base[i] = criar_pedido(N - i, (float)(N - i) * 1.5f); /* ordem inversa */
        copia[i] = base[i];
    }

    EstatisticasOrdenacao ei, em;
    comparar_ordenacoes(base, N, POR_RASTREIO, &ei, &em);

    assert(!estatisticas_falharam(&ei));
    assert(!estatisticas_falharam(&em));
    assert(ei.comparacoes == (unsigned long)N * (N - 1) / 2);
    assert(em.comparacoes < ei.comparacoes);
    assert(em.comparacoes > 0 && em.movimentacoes > 0);

    /* O vetor base não pode ser modificado */
    assert(memcmp(base, copia, sizeof base) == 0);

    /* Também funciona pelo critério valor */
    comparar_ordenacoes(base, N, POR_VALOR, &ei, &em);
    assert(!estatisticas_falharam(&ei));
    assert(!estatisticas_falharam(&em));
    assert(memcmp(base, copia, sizeof base) == 0);

    printf("[OK] Teste 7: comparar_ordenacoes (caso normal)\n");
}

/* 8. comparar_ordenacoes: casos de borda e falhas */
static void test_comparar_bordas(void) {
    Pedido base[3] = {
        criar_pedido(3, 3.0f), criar_pedido(1, 1.0f), criar_pedido(2, 2.0f)
    };
    EstatisticasOrdenacao ei, em;

    /* Ponteiros de saída NULL: não faz nada (e não quebra) */
    comparar_ordenacoes(base, 3, POR_RASTREIO, NULL, &em);
    comparar_ordenacoes(base, 3, POR_RASTREIO, &ei, NULL);
    comparar_ordenacoes(base, 3, POR_RASTREIO, NULL, NULL);

    /* vet_base NULL */
    comparar_ordenacoes(NULL, 3, POR_RASTREIO, &ei, &em);
    assert(estatisticas_falharam(&ei) && ei.erro == ORDENACAO_ARGUMENTO_INVALIDO);
    assert(estatisticas_falharam(&em) && em.erro == ORDENACAO_ARGUMENTO_INVALIDO);

    /* Menos de 2 elementos: sucesso sem trabalho */
    comparar_ordenacoes(base, 1, POR_RASTREIO, &ei, &em);
    assert(!estatisticas_falharam(&ei) && !estatisticas_falharam(&em));
    assert(ei.comparacoes == 0 && em.comparacoes == 0);
    comparar_ordenacoes(base, 0, POR_RASTREIO, &ei, &em);
    assert(!estatisticas_falharam(&ei) && !estatisticas_falharam(&em));

    /* Overflow no cálculo do tamanho em bytes */
    comparar_ordenacoes(base, SIZE_MAX, POR_RASTREIO, &ei, &em);
    assert(estatisticas_falharam(&ei) && ei.erro == ORDENACAO_OVERFLOW);
    assert(estatisticas_falharam(&em) && em.erro == ORDENACAO_OVERFLOW);

    /* Critério inexistente: os dois algoritmos reportam argumento inválido */
    comparar_ordenacoes(base, 3, (Criterio)99, &ei, &em);
    assert(estatisticas_falharam(&ei) && ei.erro == ORDENACAO_ARGUMENTO_INVALIDO);
    assert(estatisticas_falharam(&em) && em.erro == ORDENACAO_ARGUMENTO_INVALIDO);

    /* Mesmo após as falhas, o vetor base segue intacto */
    assert(base[0].cod_rastreio == 3);
    assert(base[1].cod_rastreio == 1);
    assert(base[2].cod_rastreio == 2);

    printf("[OK] Teste 8: comparar_ordenacoes (bordas e falhas)\n");
}

int main(void) {
    printf("========================================\n");
    printf("Iniciando testes unitários de Relatórios\n");
    printf("========================================\n");

    test_get_funcao_cmp();
    test_relatorio_por_rastreio();
    test_relatorio_por_valor();
    test_relatorio_e_copia();
    test_relatorio_unitario();
    test_relatorio_invalido();
    test_comparar_normal();
    test_comparar_bordas();

    printf("========================================\n");
    printf("Todos os testes passaram com sucesso!\n");
    printf("========================================\n");

    return 0;
}
