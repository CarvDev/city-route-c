#pragma once

#include <stddef.h>
#include <stdint.h>

/*
 * Utilitários compartilhados entre módulos.
 * Algumas funções pequenas são definidas aqui como "static inline"
 * para permitir que o compilador elimine o custo de chamada. 
 * Funções static inline são implementadas direto no .h. Não é um erro.
*/


/*
 * Macro para obter o número de intes de um vetor ESTÁTICO.
 * Obs: não funciona para vetores dinâmicos ou que sofreram 
 * array decay (se tornaram ponteiros para o primeiro elemento).
*/
#define NUM_ITENS(vet) (sizeof(vet) / sizeof((vet)[0]))

/*
 * Otimização para GCC/compiladores compatíveis:
 * Com __has_builtin, detecta suporte a __builtin_mul_overflow e habilita 
 * HAVE_BUILTIN_MUL_OVERFLOW para usar a detecção de overflow do compilador, 
 * que é mais eficiente. Caso contrário, usa a solução portável.
 */
#if defined(__has_builtin)
#  if __has_builtin(__builtin_mul_overflow)
#    define HAVE_BUILTIN_MUL_OVERFLOW 1
#  endif
#endif

/*
 * Função: mul_estoura_size.
 * Complexidade Temporal: O(1) no pior caso.
 * Retorna valor diferente de zero se a*b exceder SIZE_MAX; caso contrário, 0.
 * Definida como static inline no cabeçalho para otimizar chamadas frequentes.
 */
static inline int mul_estoura_size(size_t a, size_t b) {
    #ifdef HAVE_BUILTIN_MUL_OVERFLOW // detecção do compilador (mais eficiente)
        size_t r; // variável descartável
        return (int)__builtin_mul_overflow(a, b, &r);
    #else // verificação portátil baseada em divisão.
        return b != 0 && a > (SIZE_MAX / b);
    #endif
}

/*
 * Função: criar_diretorio.
 * Complexidade Temporal: O(1) no pior caso.
 * Cria o diretório indicado por `nome` com permissões POSIX 0755
 * (rwxr-xr-x), sujeitas ao umask do processo. Em Windows nativo, usa _mkdir
 * e as permissões são ignoradas (o controle é feito por ACLs).
 * Retorna 1 em caso de sucesso ou 0 em caso de falha, se `nome` 
 * for NULL/vazio ou se já houver um arquivo/diretório com esse nome.
 */
int criar_diretorio(const char *nome);

/*
 * Função: diretorio_existe.
 * Complexidade Temporal: O(1) no pior caso.
 * Retorna 1 se `nome` existir e for um diretório, ou 0 caso contrário
 * (inclusive se `nome` for NULL, vazio, não existir ou for um arquivo).
 */
int diretorio_existe(const char *nome);

/*
 * Função: paginar_arquivo.
 * Complexidade Temporal: O(1) no pior caso, desconsiderando o tempo de execução
 * do paginador externo.
 * Tenta exibir o arquivo indicado por `caminho` com `less` ou `more`,
 * conforme a disponibilidade no sistema operacional. Retorna 1 se um paginador
 * foi executado, ou 0 caso contrário (caminho inválido, arquivo inacessível,
 * paginador indisponível ou falha na execução), sem emitir mensagens.
 */
int paginar_arquivo(const char *caminho);
