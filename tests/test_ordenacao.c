#include "ordenacao.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/* ========================================================================
 * Utilitários
 * ===================================================================== */

typedef EstatisticasOrdenacao (*FuncaoOrdenacao)(void *, size_t, size_t, FuncaoCompara);

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Estrutura para testar estabilidade: ordena só por `chave` */
typedef struct {
    int chave;
    int id;
} ItemEstavel;

static int cmp_chave(const void *a, const void *b) {
    const ItemEstavel *x = a;
    const ItemEstavel *y = b;
    return (x->chave > y->chave) - (x->chave < y->chave);
}

static int esta_ordenado_int(const int *v, size_t n) {
    for (size_t i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) return 0;
    }
    return 1;
}

/* ========================================================================
 * Algoritmos de ordenação (executados para os dois algoritmos)
 * ===================================================================== */

static void ordenacao_vetor_vazio_e_unitario(FuncaoOrdenacao ordenar) {
    int unico[] = {42};
    EstatisticasOrdenacao e;

    /* Com menos de 2 elementos não há o que ordenar: sucesso, sem trabalho */
    e = ordenar(NULL, 0, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(e.comparacoes == 0 && e.movimentacoes == 0);

    e = ordenar(unico, 1, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(unico[0] == 42);
    assert(e.comparacoes == 0 && e.movimentacoes == 0);
}

static void ordenacao_casos_basicos(FuncaoOrdenacao ordenar) {
    /* Já ordenado */
    int ordenado[] = {1, 2, 3, 4, 5, 6};
    EstatisticasOrdenacao e = ordenar(ordenado, 6, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(esta_ordenado_int(ordenado, 6));

    /* Ordem inversa */
    int inverso[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    e = ordenar(inverso, 9, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    for (int i = 0; i < 9; i++) assert(inverso[i] == i + 1);

    /* Dois elementos fora de ordem */
    int dois[] = {2, 1};
    e = ordenar(dois, 2, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(dois[0] == 1 && dois[1] == 2);

    /* Valores repetidos e negativos */
    int repetidos[] = {5, -3, 5, 0, -3, 5, 1, 0};
    int esperado[] = {-3, -3, 0, 0, 1, 5, 5, 5};
    e = ordenar(repetidos, 8, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(memcmp(repetidos, esperado, sizeof esperado) == 0);

    /* Todos iguais */
    int iguais[] = {7, 7, 7, 7};
    e = ordenar(iguais, 4, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    for (int i = 0; i < 4; i++) assert(iguais[i] == 7);
}

static void ordenacao_estabilidade(FuncaoOrdenacao ordenar) {
    /* Elementos com a mesma chave devem manter a ordem relativa (por id) */
    ItemEstavel v[] = {
        {2, 0}, {1, 1}, {2, 2}, {1, 3}, {3, 4}, {2, 5}, {1, 6}, {3, 7}
    };
    EstatisticasOrdenacao e = ordenar(v, 8, sizeof(ItemEstavel), cmp_chave);
    assert(!estatisticas_falharam(&e));

    int chaves[] = {1, 1, 1, 2, 2, 2, 3, 3};
    int ids[]    = {1, 3, 6, 0, 2, 5, 4, 7};
    for (int i = 0; i < 8; i++) {
        assert(v[i].chave == chaves[i]);
        assert(v[i].id == ids[i]);
    }
}

static void ordenacao_aleatoria(FuncaoOrdenacao ordenar) {
    enum { N = 500 };
    int v[N], copia[N];
    unsigned int semente = 2024u;

    for (int i = 0; i < N; i++) {
        semente = semente * 1103515245u + 12345u;
        v[i] = (int)((semente >> 16) % 1000) - 500;
        copia[i] = v[i];
    }

    EstatisticasOrdenacao e = ordenar(v, N, sizeof(int), cmp_int);
    assert(!estatisticas_falharam(&e));
    assert(esta_ordenado_int(v, N));

    /* Soma e contagem preservadas: é uma permutação do vetor original */
    long soma_v = 0, soma_c = 0;
    for (int i = 0; i < N; i++) { soma_v += v[i]; soma_c += copia[i]; }
    assert(soma_v == soma_c);
}

static void ordenacao_argumentos_invalidos(FuncaoOrdenacao ordenar) {
    int v[] = {3, 2, 1};
    int original[] = {3, 2, 1};
    EstatisticasOrdenacao e;

    e = ordenar(NULL, 3, sizeof(int), cmp_int);
    assert(estatisticas_falharam(&e));
    assert(e.erro == ORDENACAO_ARGUMENTO_INVALIDO);
    assert(e.segundos < 0);

    e = ordenar(v, 3, sizeof(int), NULL);
    assert(estatisticas_falharam(&e));
    assert(e.erro == ORDENACAO_ARGUMENTO_INVALIDO);
    assert(memcmp(v, original, sizeof v) == 0); /* vetor intocado */

    /* tam_elemento == 0: nada a fazer, sem falha */
    e = ordenar(v, 3, 0, cmp_int);
    assert(!estatisticas_falharam(&e));

    /* qtd * tam estoura size_t: detectado antes de qualquer alocação */
    e = ordenar(v, SIZE_MAX, 2, cmp_int);
    assert(estatisticas_falharam(&e));
    assert(e.erro == ORDENACAO_OVERFLOW);
    assert(memcmp(v, original, sizeof v) == 0);
}

static void executar_suite(FuncaoOrdenacao ordenar) {
    ordenacao_vetor_vazio_e_unitario(ordenar);
    ordenacao_casos_basicos(ordenar);
    ordenacao_estabilidade(ordenar);
    ordenacao_aleatoria(ordenar);
    ordenacao_argumentos_invalidos(ordenar);
}

/* 1. Merge Sort: suíte completa */
static void test_merge_sort(void) {
    executar_suite(merge_sort);
    printf("[OK] Teste 1: Merge Sort (vazio, básicos, estabilidade, aleatório, inválidos)\n");
}

/* 2. Insertion Sort: a mesma suíte completa */
static void test_insertion_sort(void) {
    executar_suite(insertion_sort);
    printf("[OK] Teste 2: Insertion Sort (vazio, básicos, estabilidade, aleatório, inválidos)\n");
}

/* 3. Insertion Sort: contagem exata de comparações e movimentações */
static void test_insertion_estatisticas(void) {
    /* Melhor caso (ordenado), n = 5: 1 comparação por elemento (n-1) */
    int ordenado[] = {1, 2, 3, 4, 5};
    EstatisticasOrdenacao e = insertion_sort(ordenado, 5, sizeof(int), cmp_int);
    assert(e.comparacoes == 4);
    assert(e.movimentacoes == 8); /* 4 cópias da chave + 4 gravações */

    /* Pior caso (inverso), n = 5: n(n-1)/2 comparações */
    int inverso[] = {5, 4, 3, 2, 1};
    e = insertion_sort(inverso, 5, sizeof(int), cmp_int);
    assert(e.comparacoes == 10);
    assert(e.movimentacoes == 18); /* 4 chaves + 10 deslocamentos + 4 gravações */

    assert(e.segundos >= 0);
    assert(e.erro == ORDENACAO_OK);

    printf("[OK] Teste 3: Estatísticas exatas do Insertion Sort\n");
}

/* 4. Merge Sort: estatísticas coerentes e limite O(n log n) */
static void test_merge_estatisticas(void) {
    /* n = 8 já ordenado: 3 níveis x 4 comparações = 12 */
    int ordenado[] = {1, 2, 3, 4, 5, 6, 7, 8};
    EstatisticasOrdenacao e = merge_sort(ordenado, 8, sizeof(int), cmp_int);
    assert(e.comparacoes == 12);
    assert(e.movimentacoes == 48); /* por nível: 8 para o auxiliar + 8 de volta */
    assert(e.erro == ORDENACAO_OK);

    /* n = 1024: comparações <= n * log2(n) = 10240 */
    enum { N = 1024 };
    static int v[N];
    for (int i = 0; i < N; i++) v[i] = N - i;
    e = merge_sort(v, N, sizeof(int), cmp_int);
    assert(esta_ordenado_int(v, N));
    assert(e.comparacoes > 0 && e.comparacoes <= 10240);

    printf("[OK] Teste 4: Estatísticas do Merge Sort\n");
}

/* 5. Merge é bem mais barato que Insertion em entrada grande e inversa */
static void test_merge_vs_insertion(void) {
    enum { N = 2000 };
    static int a[N], b[N];
    for (int i = 0; i < N; i++) a[i] = b[i] = N - i;

    EstatisticasOrdenacao em = merge_sort(a, N, sizeof(int), cmp_int);
    EstatisticasOrdenacao ei = insertion_sort(b, N, sizeof(int), cmp_int);

    assert(memcmp(a, b, sizeof a) == 0);          /* mesmo resultado final */
    assert(ei.comparacoes == (unsigned long)N * (N - 1) / 2);
    assert(em.comparacoes < ei.comparacoes / 10); /* O(n log n) << O(n²) */

    printf("[OK] Teste 5: Merge Sort x Insertion Sort (N = 2000)\n");
}

/* 6. estatisticas_falharam */
static void test_estatisticas_falharam(void) {
    EstatisticasOrdenacao ok = {0};
    EstatisticasOrdenacao seg_negativo = { .segundos = -1 };
    EstatisticasOrdenacao com_erro = { .erro = ORDENACAO_SEM_MEMORIA };

    assert(estatisticas_falharam(NULL) == 1);
    assert(estatisticas_falharam(&ok) == 0);
    assert(estatisticas_falharam(&seg_negativo) == 1);
    assert(estatisticas_falharam(&com_erro) == 1);

    printf("[OK] Teste 6: estatisticas_falharam\n");
}

/* 7. imprimir_estatisticas: teste de fumaça (apenas não deve quebrar) */
static void test_imprimir_estatisticas(void) {
    EstatisticasOrdenacao ok = { .comparacoes = 3, .movimentacoes = 5, .segundos = 0.001 };
    EstatisticasOrdenacao falhas[] = {
        { .segundos = -1, .erro = ORDENACAO_ARGUMENTO_INVALIDO },
        { .segundos = -1, .erro = ORDENACAO_OVERFLOW },
        { .segundos = -1, .erro = ORDENACAO_SEM_MEMORIA },
        { .segundos = -1, .erro = ORDENACAO_OK }
    };

    printf("   (saída da função testada, apenas para conferência visual)\n");
    imprimir_estatisticas(&ok, "Algoritmo X");
    imprimir_estatisticas(&ok, NULL);
    imprimir_estatisticas(NULL, "Algoritmo Y");
    for (size_t i = 0; i < sizeof falhas / sizeof falhas[0]; i++) {
        imprimir_estatisticas(&falhas[i], "Algoritmo Z");
    }

    printf("[OK] Teste 7: imprimir_estatisticas (teste de fumaça)\n");
}

int main(void) {
    printf("========================================\n");
    printf("Iniciando testes unitários de Ordenação\n");
    printf("========================================\n");

    test_merge_sort();
    test_insertion_sort();
    test_insertion_estatisticas();
    test_merge_estatisticas();
    test_merge_vs_insertion();
    test_estatisticas_falharam();
    test_imprimir_estatisticas();

    printf("========================================\n");
    printf("Todos os testes passaram com sucesso!\n");
    printf("========================================\n");

    return 0;
}
