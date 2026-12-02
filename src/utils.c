#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#  include <direct.h>
#  include <sys/stat.h>
#  define CRIAR_DIR(nome) _mkdir(nome)
#  define COMANDO_DISPONIVEL "where %s >NUL 2>NUL"
#  define COMANDO_PAGINAR "%s %s"
#else
#  include <sys/stat.h>
#  define CRIAR_DIR(nome) mkdir((nome), 0755)
#  define COMANDO_DISPONIVEL "command -v %s >/dev/null 2>&1"
#  define COMANDO_PAGINAR "%s %s"
#endif

int criar_diretorio(const char *nome) {
    if (nome == NULL || nome[0] == '\0') return 0;

    return CRIAR_DIR(nome) == 0 ? 1 : 0;
}

int diretorio_existe(const char *nome) {
    if (nome == NULL || nome[0] == '\0') return 0;

    #ifdef _WIN32
        struct _stat info;
        if (_stat(nome, &info) != 0) return 0;
        return (info.st_mode & _S_IFDIR) != 0 ? 1 : 0;
    #else
        struct stat info;
        if (stat(nome, &info) != 0) return 0;
        return S_ISDIR(info.st_mode) ? 1 : 0;
    #endif
}

static int comando_disponivel(const char *programa) {
    char comando[128];
    int tamanho = snprintf(comando, sizeof(comando), COMANDO_DISPONIVEL, programa);

    if (tamanho < 0 || (size_t)tamanho >= sizeof(comando)) return 0;

    return system(comando) == 0 ? 1 : 0;
}

/* 
 * Transforma o caminho do arquivo em um argumento seguro para o shell
 * Adiciona aspas ao redor do caminho e escapa aspas simples no POSIX ('), 
 * permitindo nomes com espaços/caracteres especiais, como meu arquivo.txt, 
 * sem quebrar o comando less/more. 
 * No Windows, usa aspas duplas e rejeita caminhos com ". 
 * Aloca e retorna a string resultado; o chamador deve liberá-la com free. 
*/
static char *citar_caminho(const char *caminho) {
    size_t extras = 0;

    for (const unsigned char *p = (const unsigned char *)caminho; *p != '\0'; p++) {
        #ifdef _WIN32
            if (*p == '"') return NULL;
        #else
            if (*p == '\'') extras += 3;
        #endif
    }

    size_t tamanho = strlen(caminho) + 3 + extras;
    char *citado = malloc(tamanho);
    if (citado == NULL) return NULL;

    size_t j = 0;
    #ifdef _WIN32
        citado[j++] = '"';
    #else
        citado[j++] = '\'';
    #endif

    for (const unsigned char *p = (const unsigned char *)caminho; *p != '\0'; p++) {
        #ifndef _WIN32
            if (*p == '\'') {
                citado[j++] = '\'';
                citado[j++] = '\\';
                citado[j++] = '\'';
            }
        #endif
        citado[j++] = (char)*p;
    }

    citado[j++] = citado[0];
    citado[j] = '\0';
    return citado;
}

static int executar_paginador(const char *programa, const char *caminho) {
    char *caminho_citado = citar_caminho(caminho);
    if (caminho_citado == NULL) return 0;

    int tamanho = snprintf(NULL, 0, COMANDO_PAGINAR, programa, caminho_citado);
    if (tamanho < 0) {
        free(caminho_citado);
        return 0;
    }

    char *comando = malloc((size_t)tamanho + 1);
    if (comando == NULL) {
        free(caminho_citado);
        return 0;
    }

    snprintf(comando, (size_t)tamanho + 1, COMANDO_PAGINAR, programa, caminho_citado);
    fflush(stdout);
    int resultado = system(comando);

    free(comando);
    free(caminho_citado);
    return resultado >= 0 ? 1 : 0;
}

int paginar_arquivo(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return 0;

    FILE *arquivo = fopen(caminho, "r");
    if (arquivo == NULL) return 0;
    if (fclose(arquivo) != 0) return 0;

    #ifdef _WIN32
        static const char *const paginadores[] = { "more", "less" };
    #else
        static const char *const paginadores[] = { "less", "more" };
    #endif

    for (size_t i = 0; i < NUM_ITENS(paginadores); i++) {
        if (comando_disponivel(paginadores[i]) &&
            executar_paginador(paginadores[i], caminho)) {
            return 1;
        }
    }

    return 0;
}
