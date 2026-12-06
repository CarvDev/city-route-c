#include "historico.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Função utilitária para criar um Pedido nos testes */
static Pedido criar_pedido(int cod, float valor) {
    Pedido p = {0};
    p.cod_rastreio = cod;
    p.prioridade = 1 + (cod % 3);
    p.ordem_chegada = (unsigned long)cod;
    p.peso = 2.0f;
    p.id_destino = 5;
    p.valor = valor;
    return p;
}

/* Cria um histórico com os códigos 1..n, nessa ordem */
static Historico *criar_historico(int n) {
    Historico *h = historico_inicializar();
    assert(h != NULL);
    for (int i = 1; i <= n; i++) {
        assert(historico_registrar(h, criar_pedido(i, (float)i * 10.0f)) == 1);
    }
    return h;
}

/* Conta as linhas de um arquivo temporário já escrito */
static size_t contar_linhas(FILE *f) {
    rewind(f);
    size_t linhas = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') linhas++;
    }
    return linhas;
}

/* 1. Inicialização: histórico vazio e consistente */
static void test_inicializacao(void) {
    Historico *h = historico_inicializar();

    assert(h != NULL);
    assert(h->inicio == NULL);
    assert(h->fim == NULL);
    assert(h->tamanho == 0);

    historico_liberar(h);
    printf("[OK] Teste 1: Inicialização\n");
}

/* 2. Registro do primeiro elemento: início e fim apontam para o mesmo nó */
static void test_registro_primeiro(void) {
    Historico *h = historico_inicializar();

    assert(historico_registrar(h, criar_pedido(7, 70.0f)) == 1);
    assert(h->tamanho == 1);
    assert(h->inicio != NULL);
    assert(h->inicio == h->fim);
    assert(h->inicio->prox == NULL);
    assert(h->inicio->pedido.cod_rastreio == 7);

    historico_liberar(h);
    printf("[OK] Teste 2: Registro do primeiro pedido\n");
}

/* 3. Registro de vários: preserva a ordem de despacho (inserção no fim) */
static void test_registro_ordem(void) {
    Historico *h = criar_historico(5);

    assert(h->tamanho == 5);
    assert(h->inicio->pedido.cod_rastreio == 1);
    assert(h->fim->pedido.cod_rastreio == 5);
    assert(h->fim->prox == NULL);

    int esperado = 1;
    for (const NoHistorico *no = h->inicio; no != NULL; no = no->prox) {
        assert(no->pedido.cod_rastreio == esperado++);
    }
    assert(esperado == 6);

    historico_liberar(h);
    printf("[OK] Teste 3: Registro preserva a ordem de despacho\n");
}

/* 4. O histórico guarda uma cópia: alterar o original não afeta o registro */
static void test_registro_copia_o_pedido(void) {
    Historico *h = historico_inicializar();
    Pedido p = criar_pedido(10, 100.0f);

    assert(historico_registrar(h, p) == 1);
    p.cod_rastreio = 999;
    p.valor = 0.0f;

    assert(h->inicio->pedido.cod_rastreio == 10);
    assert(h->inicio->pedido.valor == 100.0f);

    historico_liberar(h);
    printf("[OK] Teste 4: Registro copia o pedido\n");
}

/* 5. Registro com argumentos inválidos */
static void test_registro_invalido(void) {
    assert(historico_registrar(NULL, criar_pedido(1, 1.0f)) == 0);

    /* Contador no limite: o registro falha e a lista é preservada */
    Historico *h = criar_historico(2);
    h->tamanho = SIZE_MAX;
    assert(historico_registrar(h, criar_pedido(3, 3.0f)) == 0);
    assert(h->tamanho == SIZE_MAX);
    assert(h->fim->pedido.cod_rastreio == 2);
    assert(h->fim->prox == NULL);

    h->tamanho = 2; /* restaura o valor real antes de liberar */
    historico_liberar(h);
    printf("[OK] Teste 5: Registro com argumentos inválidos\n");
}

/* 6. Busca: existente (primeiro, meio e último), inexistente */
static void test_busca(void) {
    Historico *h = criar_historico(10);

    const Pedido *p = historico_buscar(h, 1);
    assert(p != NULL && p->cod_rastreio == 1 && p->valor == 10.0f);

    p = historico_buscar(h, 6);
    assert(p != NULL && p->cod_rastreio == 6 && p->valor == 60.0f);

    p = historico_buscar(h, 10);
    assert(p != NULL && p->cod_rastreio == 10 && p->valor == 100.0f);

    assert(historico_buscar(h, 0) == NULL);
    assert(historico_buscar(h, 11) == NULL);
    assert(historico_buscar(h, -5) == NULL);

    /* O ponteiro retornado pertence ao histórico (não é uma cópia) */
    assert(historico_buscar(h, 3) == &h->inicio->prox->prox->pedido);

    historico_liberar(h);
    printf("[OK] Teste 6: Busca por código de rastreio\n");
}

/* 7. Busca em histórico vazio e NULL */
static void test_busca_vazio_e_nulo(void) {
    Historico *h = historico_inicializar();

    assert(historico_buscar(h, 1) == NULL);
    assert(historico_buscar(NULL, 1) == NULL);

    historico_liberar(h);
    printf("[OK] Teste 7: Busca em histórico vazio e NULL\n");
}

/* 8. Cópia: valores, ordem e independência em relação ao histórico */
static void test_copiar(void) {
    Historico *h = criar_historico(4);
    size_t tam = 0;

    Pedido *copia = historico_copiar(h, &tam);
    assert(copia != NULL);
    assert(tam == 4);
    for (size_t i = 0; i < tam; i++) {
        assert(copia[i].cod_rastreio == (int)i + 1);
        assert(copia[i].valor == (float)(i + 1) * 10.0f);
    }

    /* Alterar a cópia não pode alterar o histórico */
    copia[0].cod_rastreio = 12345;
    copia[3].valor = -1.0f;
    assert(h->inicio->pedido.cod_rastreio == 1);
    assert(h->fim->pedido.valor == 40.0f);
    assert(h->tamanho == 4);

    free(copia);
    historico_liberar(h);
    printf("[OK] Teste 8: Cópia independente do histórico\n");
}

/* 9. Cópia com argumentos inválidos ou histórico vazio */
static void test_copiar_invalido(void) {
    size_t tam = 123;
    Historico *vazio = historico_inicializar();
    Historico *h = criar_historico(3);

    assert(historico_copiar(NULL, &tam) == NULL);
    assert(historico_copiar(vazio, &tam) == NULL);
    assert(historico_copiar(h, NULL) == NULL);

    historico_liberar(vazio);
    historico_liberar(h);
    printf("[OK] Teste 9: Cópia com argumentos inválidos\n");
}

/* 10. Cópia defensiva: tamanho declarado maior que a lista real */
static void test_copiar_tamanho_inconsistente(void) {
    Historico *h = criar_historico(3);
    size_t tam = 0;

    h->tamanho = 5; /* simula inconsistência: só existem 3 nós */
    Pedido *copia = historico_copiar(h, &tam);
    assert(copia != NULL);
    assert(tam == 3);
    assert(copia[2].cod_rastreio == 3);

    h->tamanho = 3; /* restaura antes de liberar */
    free(copia);
    historico_liberar(h);
    printf("[OK] Teste 10: Cópia com tamanho inconsistente\n");
}

/* 11. Listagem em arquivo: cabeçalho + uma linha por pedido, na ordem */
static void test_listagem(void) {
    Historico *h = criar_historico(3);
    FILE *f = tmpfile();
    assert(f != NULL);

    historico_listar_arquivo(f, h);
    assert(contar_linhas(f) == 4); /* 1 cabeçalho + 3 pedidos */

    rewind(f);
    char linha[256];
    assert(fgets(linha, sizeof linha, f) != NULL);
    assert(strstr(linha, "Rastreio") != NULL);
    assert(strstr(linha, "Valor") != NULL);

    for (int cod = 1; cod <= 3; cod++) {
        char esperado[32];
        snprintf(esperado, sizeof esperado, "%8d |", cod);
        assert(fgets(linha, sizeof linha, f) != NULL);
        assert(strncmp(linha, esperado, strlen(esperado)) == 0);
    }
    assert(fgets(linha, sizeof linha, f) == NULL);

    fclose(f);
    historico_liberar(h);
    printf("[OK] Teste 11: Listagem em arquivo\n");
}

/* 12. Listagem de histórico vazio ou com argumentos NULL não imprime nada */
static void test_listagem_vazia_e_nula(void) {
    Historico *vazio = historico_inicializar();
    Historico *h = criar_historico(2);
    FILE *f = tmpfile();
    assert(f != NULL);

    historico_listar_arquivo(f, vazio);
    historico_listar_arquivo(f, NULL);
    assert(contar_linhas(f) == 0);

    /* saida == NULL não pode quebrar */
    historico_listar_arquivo(NULL, h);
    historico_listar_arquivo(NULL, NULL);

    fclose(f);
    historico_liberar(vazio);
    historico_liberar(h);
    printf("[OK] Teste 12: Listagem vazia e com NULL\n");
}

/* 13. Liberação: NULL, vazio e grande (vazamentos são pegos pelo ASan) */
static void test_liberacao(void) {
    historico_liberar(NULL);

    Historico *vazio = historico_inicializar();
    historico_liberar(vazio);

    Historico *grande = criar_historico(1000);
    assert(grande->tamanho == 1000);
    historico_liberar(grande);

    printf("[OK] Teste 13: Liberação de memória\n");
}

int main(void) {
    printf("========================================\n");
    printf("Iniciando testes unitários do Módulo Histórico\n");
    printf("========================================\n");

    test_inicializacao();
    test_registro_primeiro();
    test_registro_ordem();
    test_registro_copia_o_pedido();
    test_registro_invalido();
    test_busca();
    test_busca_vazio_e_nulo();
    test_copiar();
    test_copiar_invalido();
    test_copiar_tamanho_inconsistente();
    test_listagem();
    test_listagem_vazia_e_nula();
    test_liberacao();

    printf("========================================\n");
    printf("Todos os testes passaram com sucesso!\n");
    printf("========================================\n");

    return 0;
}
