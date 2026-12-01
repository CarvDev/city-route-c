#include "utils.h"

#ifdef _WIN32
#  include <direct.h>
#  include <sys/stat.h>
#  define CRIAR_DIR(nome) _mkdir(nome)
#else
#  include <sys/stat.h>
#  define CRIAR_DIR(nome) mkdir((nome), 0755)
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
