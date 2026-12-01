#pragma once

#include <stdio.h>
#include "tipos.h"

/*
 * Função: imprimir_pedido_arquivo.
 * Complexidade Temporal: O(1) no pior caso.
 * Imprime em uma linha os campos de um pedido no fluxo `saida`, seguindo o
 * formato de colunas definido por `imprimir_cabecalho_pedidos_arquivo`.
 * Não imprime nada se `p` ou `saida` for NULL.
 */
void imprimir_pedido_arquivo(FILE *saida, const Pedido *p);

/*
 * Função: imprimir_cabecalho_pedidos_arquivo.
 * Complexidade Temporal: O(1) no pior caso.
 * Imprime o cabeçalho das colunas no fluxo `saida`.
 * Não imprime nada se `saida` for NULL.
 */
void imprimir_cabecalho_pedidos_arquivo(FILE *saida);

/*
 * Função: imprimir_pedido.
 * Complexidade Temporal: O(1) no pior caso.
 * Imprime em uma linha os campos de um pedido na saída padrão, seguindo o
 * formato de colunas definido por `imprimir_cabecalho_pedidos`.
 * Não imprime nada se `p` for NULL.
 */
void imprimir_pedido(const Pedido *p);

/*
 * Função: imprimir_cabecalho_pedidos.
 * Complexidade Temporal: O(1) no pior caso.
 * Imprime o cabeçalho das colunas utilizadas nas listagens de pedidos na
 * saída padrão.
 */
void imprimir_cabecalho_pedidos(void);
