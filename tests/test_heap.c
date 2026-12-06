#include "heap.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

/* Função utilitária para criar um Pedido nos testes */
static Pedido criar_pedido(int cod, int prioridade) {
    Pedido p = {0};
    p.cod_rastreio = cod;
    p.prioridade = prioridade;
    p.peso = 1.5f;
    p.id_destino = 10;
    p.valor = 99.90f;
    return p;
}

/* Verifica a propriedade do heap mínimo: nenhum filho vem antes do pai */
static int heap_valido(const HeapPedidos *h) {
    for (size_t i = 1; i < h->tamanho; i++) {
        const Pedido *pai = &h->dados[(i - 1) / 2];
        const Pedido *filho = &h->dados[i];
        if (filho->prioridade < pai->prioridade) return 0;
        if (filho->prioridade == pai->prioridade &&
            filho->ordem_chegada < pai->ordem_chegada) return 0;
    }
    return 1;
}

/* 1. Heap vazio (zerado) e consultas básicas */
static void test_heap_vazio(void) {
    HeapPedidos h = {0};
    Pedido saida;

    assert(heap_proximo(&h) == NULL);
    assert(heap_extrair(&h, &saida) == 0);
    assert(heap_extrair(&h, NULL) == 0);
    assert(h.tamanho == 0);

    printf("[OK] Teste 1: Heap vazio\n");
}

/* 2. Inserção: sucesso, tamanho, topo e ordem_chegada atribuída pelo heap */
static void test_insercao_basica(void) {
    HeapPedidos h = {0};

    assert(heap_inserir(&h, criar_pedido(100, 2)) == 1);
    assert(h.tamanho == 1);
    assert(h.capacidade >= 1);

    const Pedido *topo = heap_proximo(&h);
    assert(topo != NULL);
    assert(topo->cod_rastreio == 100);
    assert(topo->ordem_chegada == 0);

    /* O heap sobrescreve ordem_chegada, mesmo que o chamador tenha preenchido */
    Pedido p = criar_pedido(101, 2);
    p.ordem_chegada = 9999;
    assert(heap_inserir(&h, p) == 1);
    assert(h.tamanho == 2);
    assert(h.proxima_ordem == 2);

    free(h.dados);
    printf("[OK] Teste 2: Inserção básica e ordem de chegada\n");
}

/* 3. Todos os campos do pedido chegam intactos na extração */
static void test_integridade_dos_campos(void) {
    HeapPedidos h = {0};
    Pedido p = {
        .cod_rastreio = 4242, .prioridade = 1, .peso = 12.25f,
        .id_destino = 77, .valor = 350.75f
    };
    assert(heap_inserir(&h, p) == 1);

    Pedido saida = {0};
    assert(heap_extrair(&h, &saida) == 1);
    assert(saida.cod_rastreio == 4242);
    assert(saida.prioridade == 1);
    assert(saida.peso == 12.25f);
    assert(saida.id_destino == 77);
    assert(saida.valor == 350.75f);
    assert(saida.ordem_chegada == 0);

    free(h.dados);
    printf("[OK] Teste 3: Integridade dos campos\n");
}

/* 4. heap_proximo apenas consulta: não remove nada */
static void test_proximo_nao_remove(void) {
    HeapPedidos h = {0};
    heap_inserir(&h, criar_pedido(1, 3));
    heap_inserir(&h, criar_pedido(2, 1));

    for (int i = 0; i < 3; i++) {
        const Pedido *topo = heap_proximo(&h);
        assert(topo != NULL);
        assert(topo->cod_rastreio == 2);
        assert(h.tamanho == 2);
    }

    free(h.dados);
    printf("[OK] Teste 4: heap_proximo não remove o topo\n");
}

/* 5. Extração respeita a prioridade (1 sai antes de 2, que sai antes de 3) */
static void test_ordem_por_prioridade(void) {
    HeapPedidos h = {0};
    int prioridades[] = {3, 1, 2, 3, 1, 2, 1, 3};
    size_t total = sizeof(prioridades) / sizeof(prioridades[0]);

    for (size_t i = 0; i < total; i++) {
        assert(heap_inserir(&h, criar_pedido((int)i, prioridades[i])) == 1);
        assert(heap_valido(&h));
    }

    int anterior = 0;
    Pedido saida;
    for (size_t i = 0; i < total; i++) {
        assert(heap_extrair(&h, &saida) == 1);
        assert(saida.prioridade >= anterior);
        anterior = saida.prioridade;
        assert(heap_valido(&h));
    }
    assert(h.tamanho == 0);
    assert(heap_proximo(&h) == NULL);

    free(h.dados);
    printf("[OK] Teste 5: Ordem de extração por prioridade\n");
}

/* 6. Desempate FIFO: mesma prioridade sai na ordem de chegada */
static void test_desempate_fifo(void) {
    HeapPedidos h = {0};

    for (int i = 0; i < 20; i++) {
        assert(heap_inserir(&h, criar_pedido(500 + i, 2)) == 1);
    }

    Pedido saida;
    for (int i = 0; i < 20; i++) {
        assert(heap_extrair(&h, &saida) == 1);
        assert(saida.cod_rastreio == 500 + i);
        assert(saida.ordem_chegada == (unsigned long)i);
    }

    free(h.dados);
    printf("[OK] Teste 6: Desempate FIFO\n");
}

/* 7. Prioridade e FIFO combinados */
static void test_prioridade_e_fifo_combinados(void) {
    HeapPedidos h = {0};

    heap_inserir(&h, criar_pedido(1, 3));
    heap_inserir(&h, criar_pedido(2, 1));
    heap_inserir(&h, criar_pedido(3, 3));
    heap_inserir(&h, criar_pedido(4, 1));
    heap_inserir(&h, criar_pedido(5, 2));

    int esperado[] = {2, 4, 5, 1, 3};
    Pedido saida;
    for (size_t i = 0; i < 5; i++) {
        assert(heap_extrair(&h, &saida) == 1);
        assert(saida.cod_rastreio == esperado[i]);
    }

    free(h.dados);
    printf("[OK] Teste 7: Prioridade + FIFO combinados\n");
}

/* 8. Crescimento dinâmico: capacidade inicial 8, dobra conforme necessário */
static void test_crescimento_dinamico(void) {
    HeapPedidos h = {0};

    for (int i = 0; i < 100; i++) {
        assert(heap_inserir(&h, criar_pedido(i, 1 + (i % 3))) == 1);
        assert(h.capacidade >= h.tamanho);
    }
    assert(h.tamanho == 100);
    assert(h.capacidade == 128);
    assert(heap_valido(&h));

    free(h.dados);
    printf("[OK] Teste 8: Crescimento dinâmico da capacidade\n");
}

/* 9. Extração com saida == NULL remove o topo sem copiar */
static void test_extrair_sem_saida(void) {
    HeapPedidos h = {0};
    heap_inserir(&h, criar_pedido(1, 2));
    heap_inserir(&h, criar_pedido(2, 1));

    assert(heap_extrair(&h, NULL) == 1);
    assert(h.tamanho == 1);
    assert(heap_proximo(&h)->cod_rastreio == 1);

    assert(heap_extrair(&h, NULL) == 1);
    assert(h.tamanho == 0);
    assert(heap_extrair(&h, NULL) == 0);

    free(h.dados);
    printf("[OK] Teste 9: Extração com saida NULL\n");
}

/* 10. Intercalação de inserções e extrações */
static void test_intercalacao(void) {
    HeapPedidos h = {0};
    Pedido saida;

    heap_inserir(&h, criar_pedido(1, 3));
    heap_inserir(&h, criar_pedido(2, 2));
    assert(heap_extrair(&h, &saida) == 1 && saida.cod_rastreio == 2);

    heap_inserir(&h, criar_pedido(3, 1));
    heap_inserir(&h, criar_pedido(4, 2));
    assert(heap_extrair(&h, &saida) == 1 && saida.cod_rastreio == 3);
    assert(heap_extrair(&h, &saida) == 1 && saida.cod_rastreio == 4);
    assert(heap_extrair(&h, &saida) == 1 && saida.cod_rastreio == 1);
    assert(heap_extrair(&h, &saida) == 0);

    /* Heap esvaziado continua utilizável */
    assert(heap_inserir(&h, criar_pedido(5, 1)) == 1);
    assert(heap_proximo(&h)->cod_rastreio == 5);

    free(h.dados);
    printf("[OK] Teste 10: Inserções e extrações intercaladas\n");
}

/* 11. Teste de estresse: 2000 pedidos pseudoaleatórios saem em ordem total */
static void test_estresse(void) {
    HeapPedidos h = {0};
    const int total = 2000;
    unsigned int semente = 12345u;

    for (int i = 0; i < total; i++) {
        semente = semente * 1103515245u + 12345u;
        int prioridade = 1 + (int)((semente >> 16) % 3);
        assert(heap_inserir(&h, criar_pedido(i, prioridade)) == 1);
    }
    assert(heap_valido(&h));

    Pedido anterior;
    assert(heap_extrair(&h, &anterior) == 1);

    Pedido atual;
    for (int i = 1; i < total; i++) {
        assert(heap_extrair(&h, &atual) == 1);
        assert(atual.prioridade > anterior.prioridade ||
              (atual.prioridade == anterior.prioridade &&
               atual.ordem_chegada > anterior.ordem_chegada));
        anterior = atual;
    }
    assert(h.tamanho == 0);

    free(h.dados);
    printf("[OK] Teste 11: Estresse com 2000 pedidos\n");
}

/* 12. Ponteiros NULL e limite do contador de chegada */
static void test_robustez(void) {
    Pedido saida;

    assert(heap_inserir(NULL, criar_pedido(1, 1)) == 0);
    assert(heap_proximo(NULL) == NULL);
    assert(heap_extrair(NULL, &saida) == 0);

    /* Contador de chegada esgotado: a inserção falha e o heap é preservado */
    HeapPedidos h = {0};
    heap_inserir(&h, criar_pedido(1, 1));
    h.proxima_ordem = ULONG_MAX;
    assert(heap_inserir(&h, criar_pedido(2, 1)) == 0);
    assert(h.tamanho == 1);
    assert(heap_proximo(&h)->cod_rastreio == 1);

    free(h.dados);
    printf("[OK] Teste 12: Robustez (NULL e contador esgotado)\n");
}

int main(void) {
    printf("========================================\n");
    printf("Iniciando testes unitários do Módulo Heap\n");
    printf("========================================\n");

    test_heap_vazio();
    test_insercao_basica();
    test_integridade_dos_campos();
    test_proximo_nao_remove();
    test_ordem_por_prioridade();
    test_desempate_fifo();
    test_prioridade_e_fifo_combinados();
    test_crescimento_dinamico();
    test_extrair_sem_saida();
    test_intercalacao();
    test_estresse();
    test_robustez();

    printf("========================================\n");
    printf("Todos os testes passaram com sucesso!\n");
    printf("========================================\n");

    return 0;
}
