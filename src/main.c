#include <stdio.h>
#include <string.h>
#include <locale.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "caminhos_dados.h"
#include "entrada.h"
#include "menu.h"
#include "sistema.h"
#include "ui_relatorio.h"
#include "utils.h"

int main(int argc, char **argv) {
    #ifdef _WIN32
    /* 
      * Força o terminal do Windows a interpretar os bytes enviados 
      * para stdout como UTF-8, para uso de acentos e outros 
      * caracteres especiais.
    */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_CTYPE, ".UTF-8");
    #else 
    setlocale(LC_CTYPE, ""); // Padrão para sistemas POSIX
    #endif
    setlocale(LC_NUMERIC, "C"); // Manter '.' como separador decimal
    
    /* --- Tratamento dos argumentos cli --- */
    int modo_benchmark = 0;
    // --help
    if (argc == 2 && argv[1] != NULL &&
        (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        exibir_ajuda();
        return 0;
    }

    // --benchmark
    if (argc == 2 && argv[1] != NULL && strcmp(argv[1], "--benchmark") == 0) {
        modo_benchmark = 1;
    } 
    
    // uso incorreto da cli
    if (argc != 1 && !modo_benchmark) {
        if (argc == 2 && argv[1] != NULL) {
            fprintf(stderr, "[ERRO] Opção desconhecida: %s\n", argv[1]);
        } else {
            fprintf(stderr, "[ERRO] Número de argumentos inválido.\n");
        }
        fprintf(stderr, "Uso: %s [--help] [--benchmark]\n", argv[0]);
        return 1;
    }


    /* --- Execução principal --- */
    // Cria o diretório de dados se não existir
    if (!diretorio_existe(DIR_DADOS)) {
        if (!criar_diretorio(DIR_DADOS)) {
            fprintf(stderr, "[ERRO] Falha ao criar o diretório '%s': ", DIR_DADOS);
            perror("");
            return 1;
        }
    }

    // Inicia o sistema
    Sistema s;
    ErroSistema erro = SIS_OK;
    if (!sistema_iniciar(&s, &erro)) {
        avisar_erro_sistema(erro);
        fprintf(stderr, "\n");
        return 1;
    }

    if (modo_benchmark) {
        int ok = executar_benchmark(&s);
        sistema_encerrar(&s);
        return ok ? 0 : 1;
    }

    iniciar_menu(&s);
    if (entrada_fim_de_entrada()) {
        fprintf(stderr, "\n[AVISO] Entrada encerrada. O programa será finalizado.\n");
    }
    sistema_encerrar(&s);
    return 0;
}
