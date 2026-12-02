#include "entrada.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int entrada_encerrada = 0;

static void marcar_fim(void) {
    entrada_encerrada = 1;
}

static void definir_erro(ErroEntrada *erro, ErroEntrada motivo) {
    if (erro != NULL) *erro = motivo;
}

int entrada_fim_de_entrada(void) {
    return entrada_encerrada;
}

void avisar_erro_entrada(const char *campo, ErroEntrada erro) {
    const char *motivo;

    if (erro == ENTRADA_FIM) return;

    switch (erro) {
        case ENTRADA_FORA_INTERVALO: motivo = "valor fora do intervalo permitido"; break;
        case ENTRADA_LINHA_LONGA:    motivo = "linha muito longa"; break;
        case ENTRADA_NAO_FINITA:     motivo = "número infinito ou NaN"; break;
        case ENTRADA_INVALIDA:       motivo = "formato inválido"; break;
        default:                     motivo = "falha na leitura"; break;
    }

    if (campo != NULL && campo[0] != '\0') {
        fprintf(stderr, "[AVISO] %s: %s. ", campo, motivo);
    } else {
        fprintf(stderr, "[AVISO] %s. ", motivo);
    }
}

/*
 * Valida se a string não é vazia percorrendo seus caracteres e verificando se
 * pelo menos um deles não é um espaço em branco.
 */
static int string_vazia(const char *s) {
    if (s == NULL) return 1;

    for (; *s != '\0'; s++) {
        if (!isspace((unsigned char)*s)) return 0;
    }
    return 1;
}

void limpar_buffer(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
    if (c == EOF) marcar_fim();
}

/*
 * Lê uma linha completa em buf. Linhas maiores que o buffer são descartadas.
 * O fim da entrada é registrado de forma acumulativa para evitar leituras
 * repetidas em EOF (que causariam mensagens em loop).
 */
static int ler_linha(char *buf, size_t tam, ErroEntrada *erro) {
    if (entrada_encerrada) {
        definir_erro(erro, ENTRADA_FIM);
        return 0;
    }

    if (!fgets(buf, (int)tam, stdin)) {
        marcar_fim();
        definir_erro(erro, ENTRADA_FIM);
        return 0;
    }

    if (strchr(buf, '\n') == NULL && !feof(stdin)) {
        limpar_buffer();
        definir_erro(erro, ENTRADA_LINHA_LONGA);
        return 0;
    }

    definir_erro(erro, ENTRADA_OK);
    return 1;
}

int ler_string(char *restrict dest, size_t tam, ErroEntrada *erro) {
    if (dest == NULL || tam == 0 || tam > INT_MAX) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    if (!ler_linha(dest, tam, erro)) {
        dest[0] = '\0';
        return 0;
    }

    char *ptr = &dest[strcspn(dest, "\n")];
    if (*ptr == '\n') *ptr = '\0';

    if (string_vazia(dest)) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    definir_erro(erro, ENTRADA_OK);
    return 1;
}

int ler_int(int *dest, ErroEntrada *erro) {
    if (dest == NULL) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    char buf[64];
    if (!ler_linha(buf, sizeof buf, erro)) return 0;

    char *fim;
    errno = 0;
    long v = strtol(buf, &fim, 10);

    if (fim == buf) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    if (errno == ERANGE || v < INT_MIN || v > INT_MAX) {
        definir_erro(erro, ENTRADA_FORA_INTERVALO);
        return 0;
    }

    while (*fim != '\0' && isspace((unsigned char)*fim)) fim++;
    if (*fim != '\0') {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    *dest = (int)v;
    definir_erro(erro, ENTRADA_OK);
    return 1;
}

int ler_double(double *dest, ErroEntrada *erro) {
    if (dest == NULL) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    char buf[128];
    if (!ler_linha(buf, sizeof buf, erro)) return 0;

    int tem_decimal = 0;
    for (char *p = buf; *p != '\0'; p++) {
        unsigned char c = (unsigned char)*p;

        if (c == ',' || c == '.') {
            if (tem_decimal) {
                definir_erro(erro, ENTRADA_INVALIDA);
                return 0;
            }
            tem_decimal = 1;
            if (c == ',') *p = '.';
        } else if (c == 'x' || c == 'X') {
            // Rejeitar hexadecimal
            definir_erro(erro, ENTRADA_INVALIDA);
            return 0;
        }
    }

    char *fim;
    errno = 0;
    double v = strtod(buf, &fim);

    if (fim == buf) {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    while (*fim != '\0' && isspace((unsigned char)*fim)) fim++;
    if (*fim != '\0') {
        definir_erro(erro, ENTRADA_INVALIDA);
        return 0;
    }

    if (errno == ERANGE) {
        definir_erro(erro, ENTRADA_FORA_INTERVALO);
        return 0;
    }

    if (!isfinite(v)) {
        definir_erro(erro, ENTRADA_NAO_FINITA);
        return 0;
    }

    *dest = v;
    definir_erro(erro, ENTRADA_OK);
    return 1;
}

void pausar(const char *mensagem) {
    if (mensagem != NULL) {
        printf("%s", mensagem);
        fflush(stdout);
    }

    if (entrada_encerrada) return;

    int c = getchar();
    if (c == EOF) {
        marcar_fim();
    } else if (c != '\n') {
        limpar_buffer();
    }
}
