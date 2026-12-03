#pragma once

#include "tipos.h"

// para guardar o estado, inicializado na main 
typedef struct Sistema {
    NoBST       *pontos;
    HeapPedidos  fila;
    Historico   *historico;
} Sistema;

/*
 * Motivos de falha das operações de negócio do sistema.
 * SIS_OK indica sucesso; os demais identificam a causa da falha.
 */
typedef enum {
    SIS_OK = 0,
    SIS_ARGUMENTO_INVALIDO,
    SIS_DADOS_INVALIDOS,
    SIS_SEM_MEMORIA,
    SIS_DESTINO_INEXISTENTE,
    SIS_RASTREIO_DUPLICADO,
    SIS_PONTO_COM_PENDENCIAS,
    SIS_PONTO_INEXISTENTE,
    SIS_SEM_PEDIDOS,
    SIS_OVERFLOW
} ErroSistema;

/*
 * Função: sistema_iniciar.
 * Complexidade Temporal: O(1) no pior caso.
 * Inicializa o estado do sistema com todos os campos zerados, 
 * alocando o histórico dinamicamente com historico_inicializar. 
 * Retorna 0 se `s` for NULL ou se a alocação falhar. O motivo é
 * gravado em `erro` (opcional, pode ser NULL): SIS_ARGUMENTO_INVALIDO
 * ou SIS_SEM_MEMORIA.
 */
int sistema_iniciar(Sistema *s, ErroSistema *erro);

/*
 * Função: sistema_encerrar.
 * Complexidade Temporal: O(p + h) no pior caso, para p pontos na BST e h
 * pedidos no histórico.
 * Libera a memória alocada pelo sistema e zera seus campos. Segura quando
 * `s` for NULL.
 */
void sistema_encerrar(Sistema *s);

/*
 * Função: sistema_inserir_pedido.
 * Complexidade Temporal: O(p + n + h) no pior caso, para p pontos,
 * n pedidos pendentes e h despachos.
 * Valida os dados, o destino e a unicidade do rastreio antes de inserir.
 * Retorna 1 em caso de sucesso ou 0 em caso de falha, gravando o motivo
 * em `erro` (opcional, pode ser NULL): SIS_ARGUMENTO_INVALIDO,
 * SIS_DADOS_INVALIDOS, SIS_DESTINO_INEXISTENTE, SIS_RASTREIO_DUPLICADO,
 * SIS_SEM_MEMORIA ou SIS_OVERFLOW.
 */
int sistema_inserir_pedido(Sistema *s, Pedido pedido, ErroSistema *erro);

/*
 * Função: sistema_despachar.
 * Complexidade Temporal: O(log n) no pior caso, para n pedidos pendentes.
 * Registra o próximo pedido e o remove da fila. Copia o pedido para saida,
 * se informada. Retorna 1 em caso de sucesso ou 0 se não puder despachar,
 * gravando o motivo em `erro` (opcional, pode ser NULL): SIS_SEM_PEDIDOS,
 * SIS_SEM_MEMORIA, SIS_OVERFLOW ou SIS_ARGUMENTO_INVALIDO.
 * Em caso de falha de alocação, o pedido permanece pendente.
 */
int sistema_despachar(Sistema *s, Pedido *saida, ErroSistema *erro);

/*
 * Função: sistema_excluir_ponto.
 * Complexidade Temporal: O(n + p) no pior caso, para n pedidos pendentes
 * e p pontos. Retorna 1 se remover o ponto, ou 0 em caso de falha, gravando
 * o motivo em `erro` (opcional, pode ser NULL): SIS_PONTO_INEXISTENTE,
 * SIS_PONTO_COM_PENDENCIAS ou SIS_ARGUMENTO_INVALIDO.
 */
int sistema_excluir_ponto(Sistema *s, int id, ErroSistema *erro);

/*
 * Função: sistema_carga_teste.
 * Complexidade Temporal: O(p² + n²) no pior caso, para p pontos e
 * n = 2 * qtd_pedidos pedidos gerados. Cada inserção na BST pode custar
 * O(p) (árvore degenerada) e cada inserção de pedido valida unicidade em
 * O(n) pela RF04. O espaço auxiliar é O(p + n).
 * Descarta o estado atual (reset) e repovoa a BST, o heap e o histórico:
 * gera `qtd_pontos` pontos e `qtd_pedidos * 2` pedidos, despachando um a
 * cada duas inserções (RF06). Usa aleatoriedade (Fisher-Yates e sorteios),
 * de modo que a carga não é determinística. A prioridade é sorteada de
 * forma ponderada: 10% Expressa, 30% VIP e 60% Convencional.
 * Retorna 1 em caso de sucesso ou 0 se os argumentos forem inválidos,
 * houver overflow de tamanho ou falha de alocação, gravando o motivo em
 * `erro` (opcional, pode ser NULL). Falhas após o reset deixam o sistema
 * vazio ou parcialmente preenchido.
 */
int sistema_carga_teste(Sistema *s, size_t qtd_pontos, size_t qtd_pedidos,
    ErroSistema *erro);
