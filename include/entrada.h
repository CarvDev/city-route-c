#pragma once

#include <stddef.h>

/*
 * Motivos reportados pelas funções de leitura de entrada.
 * ENTRADA_OK indica sucesso; os demais identificam a causa da falha.
 */
typedef enum {
    ENTRADA_OK = 0,
    ENTRADA_INVALIDA,
    ENTRADA_FIM,
    ENTRADA_FORA_INTERVALO,
    ENTRADA_LINHA_LONGA,
    ENTRADA_NAO_FINITA
} ErroEntrada;

/*
 * Função: limpar_buffer.
 * Complexidade Temporal: O(n) no pior caso, onde n é o número de caracteres restantes na linha.
 * Descarta os caracteres restantes do buffer de entrada até '\n' ou EOF.
 * Se encontrar EOF, registra o fim da entrada (consulte entrada_fim_de_entrada).
 */
void limpar_buffer(void);

/*
 * Função: entrada_fim_de_entrada.
 * Complexidade Temporal: O(1) no pior caso.
 * Informa se alguma leitura encontrou EOF ou erro de leitura na entrada padrão.
 * O estado é acumulativo: uma vez detectado o fim, as leituras seguintes falham
 * imediatamente com ENTRADA_FIM e não tentam ler novamente.
 */
int entrada_fim_de_entrada(void);

/*
 * Função: avisar_erro_entrada.
 * Complexidade Temporal: O(1) no pior caso.
 * Imprime em stderr uma mensagem de aviso para o motivo informado. Se campo
 * não for NULL, o nome do campo é incluído no aviso. Não imprime nada para
 * ENTRADA_FIM (o encerramento é informado ao final do programa).
 */
void avisar_erro_entrada(const char *campo, ErroEntrada erro);

/*
 * Função: ler_string.
 * Complexidade Temporal: O(n) no pior caso, onde n é o tamanho máximo lido.
 * Lê uma linha em dest (remove '\n') e retorna 1 em caso de sucesso.
 * Retorna 0 se dest for NULL, tam for inválido, a leitura falhar, a linha for
 * truncada ou a string resultante for vazia. Nesses casos, dest[0] recebe '\0'
 * e o motivo é escrito em erro (opcional, pode ser NULL).
 */
int ler_string(char *restrict dest, size_t tam, ErroEntrada *erro);

/*
 * Função: ler_int.
 * Complexidade Temporal: O(n) no pior caso, onde n é o tamanho da linha lida.
 * Lê uma linha da entrada padrão, converte o conteúdo para int e grava em dest.
 * Retorna 1 em caso de sucesso e 0 se dest for NULL, houver erro/EOF, a linha
 * for truncada, não houver dígitos, restar caracteres após o número ou o valor
 * estiver fora do intervalo de int; o motivo é escrito em erro (pode ser NULL).

 * Estratégia contra overflow: scanf("%d") possui comportamento indefinido para
 * overflow de inteiros, por isso a leitura é feita com fgets em um buffer de
 * tamanho fixo (64 bytes), enquanto a conversão usa strtol, que retorna um long
 * int. Após a conversão, o valor é comparado com INT_MIN e INT_MAX antes do
 * cast e somente após todas as validações passarem o cast é executado.
 */
int ler_int(int *dest, ErroEntrada *erro);

/*
 * Função: ler_double.
 * Complexidade Temporal: O(n) no pior caso, onde n é o número de caracteres lidos.
 * Lê uma linha da entrada padrão e grava um double em dest. Aceita tanto '.'
 * quanto ',' como separador de casas decimais (por exemplo, -14.8167 e
 * -14,8167 são equivalentes). Retorna 1 em caso de sucesso e 0 se dest for NULL,
 * houver erro/EOF, a linha for truncada, o formato for inválido, restar
 * caracteres após o número, o valor estiver fora do intervalo de double ou
 * não for finito (NaN/infinito); o motivo é escrito em erro (pode ser NULL).
 */
int ler_double(double *dest, ErroEntrada *erro);

/*
 * Função: pausar.
 * Complexidade Temporal: O(n) no pior caso, onde n é o número de caracteres restantes na linha.
 * Exibe mensagem opcional e aguarda ENTER; não exibe nada se mensagem for NULL.
 * Se a entrada já tiver sido encerrada, retorna imediatamente.
 */
void pausar(const char *mensagem);
