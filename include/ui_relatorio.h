#pragma once

#include "sistema.h"

/*
 * Função: menu_relatorios.
 * Complexidade Temporal: O(1) por iteração, alem do custo da ação escolhida.
 * Executa o submenu do Modulo 4 (relatorios e ordenacao).
 */
void menu_relatorios(struct Sistema *s);

/*
 * Função: executar_benchmark.
 * Complexidade Temporal: O(n^2) no pior caso, dominado pelo Insertion Sort,
 * para n pedidos em cada rodada.
 * Carrega o sistema com 100, 1.000 e 10.000 dados de teste, imprime as
 * estatísticas de comparação para os dois critérios em cada rodada e descarta
 * os dados entre rodadas. Retorna 1 em caso de sucesso ou 0 em caso de falha.
 */
int executar_benchmark(struct Sistema *s);
