#include <stddef.h>
#include <stdio.h>

#include "entrada.h"
#include "menu.h"
#include "sistema.h"
#include "utils.h"
#include "ui_ponto.h"
#include "ui_pedido.h"
#include "ui_historico.h"
#include "ui_relatorio.h"

static const char *PROMPT = "> ";

// Exibe o cabeçalho do sistema seguido do título da tela atual.
static void exibir_cabecalho(const char *titulo) {
    printf("\n");
    printf("==========================================\n");
    printf("              CITYROUTE C\n");
    printf("   Logística Urbana e Gestão de Pedidos\n");
    printf("==========================================\n");
    printf("%s\n", titulo);
    puts(LINHA_PADRAO);
}

void exibir_ajuda(void) {
    puts(
        "CityRoute C - Sistema de Logística Urbana e Gerenciamento de Pedidos\n"
        "\n"
        "Uso:\n"
        "  ./cityroute [OPÇÕES]\n"
        "\n"
        "Opções:\n"
        "  -h, --help     Exibe este manual e encerra sem abrir o menu.\n"
        "  --benchmark    Executa benchmark (100, 1.000, 10.000 dados) e encerra.\n"
        "  (nenhuma)      Inicia o menu interativo.\n"
        "\n"
        "Menu principal:\n"
        "  1 - Pontos de Entrega   Cadastrar, buscar, listar e excluir pontos (BST).\n"
        "  2 - Pedidos             Inserir, consultar, despachar e listar pendentes (heap).\n"
        "  3 - Histórico           Listar entregas e buscar por rastreio (lista).\n"
        "  4 - Relatórios          Relatório ordenado, comparação e carga de dados.\n"
        "  5 - Ajuda               Exibe este manual.\n"
        "  0 - Sair                Encerra o programa e libera a memória.\n"
        "\n"
        "Navegação:\n"
        "  Digite o número da opção e pressione ENTER; 0 volta ou sai.\n"
        "  Após cada operação, pressione ENTER na pausa exibida.\n"
        "  Listagens com mais de 30 itens são gravadas em dados/ e abertas em more ou less\n"
        "  quando disponível; sem paginador, o programa apenas informa o arquivo.\n"
        "  No paginador: setas/Page Down ou ENTER/ESPAÇO descem; seta para cima ou Page Up\n"
        "  sobem (nem sempre disponível, especialmente no more); pressione q para sair.\n"
        "\n"
        "Dados digitados:\n"
        "  Inteiros: um valor por linha (ID, rastreio, prioridade 1/2/3).\n"
        "  Nome do local: texto não vazio de até 99 caracteres.\n"
        "  Decimais: use ponto ou vírgula (ex.: -14.8167 ou -14,8167); peso > 0 e valor >= 0.\n"
        "  Prioridade: 1 Expressa, 2 VIP, 3 Convencional; desempate por ordem de chegada.\n"
        "\n"
        "Exemplos:\n"
        "  ./cityroute             Inicia o menu interativo.\n"
        "  ./cityroute --help      Exibe este manual.\n"
        "  ./cityroute --benchmark Executa o benchmark e encerra."
    );
}

void avisar_erro_sistema(ErroSistema erro) {
    switch (erro) {
        case SIS_OK:
            break;
        case SIS_ARGUMENTO_INVALIDO:
            fprintf(stderr, "[ERRO] Operação inválida. ");
            break;
        case SIS_DADOS_INVALIDOS:
            fprintf(stderr, "[AVISO] Dados do pedido inválidos. ");
            break;
        case SIS_SEM_MEMORIA:
            fprintf(stderr, "[ERRO] Falha de alocação de memória. ");
            break;
        case SIS_DESTINO_INEXISTENTE:
            fprintf(stderr, "[AVISO] Destino inexistente: cadastre o ponto antes de inserir o pedido. ");
            break;
        case SIS_RASTREIO_DUPLICADO:
            fprintf(stderr, "[AVISO] Código de rastreio já utilizado em outro pedido. ");
            break;
        case SIS_PONTO_COM_PENDENCIAS:
            fprintf(stderr, "[AVISO] O ponto possui pedidos pendentes e não pode ser excluído. ");
            break;
        case SIS_PONTO_INEXISTENTE:
            fprintf(stderr, "[AVISO] Ponto de entrega não encontrado. ");
            break;
        case SIS_SEM_PEDIDOS:
            fprintf(stderr, "[AVISO] Nenhum pedido pendente. ");
            break;
        case SIS_OVERFLOW:
            fprintf(stderr, "[ERRO] Limite numérico excedido. ");
            break;
        default:
            fprintf(stderr, "[ERRO] Falha desconhecida. ");
            break;
    }
}

// Imprime o prompt definido globalmente
void exibir_prompt(void) {
    printf("%s", PROMPT);
    fflush(stdout);
}

// Informa que a funcionalidade escolhida ainda será implementada.
static void exibir_placeholder(void) {
    printf("[AVISO] Esta funcionalidade do módulo será implementada em breve. ");
    pausar("Pressione ENTER para continuar... ");
}

// Wrapper para passar exibir_ajuda como item de menu
static void menu_ajuda(struct Sistema *s) {
    (void)s; // para evitar "warning: unused parameter" 
    puts(LINHA_PADRAO);
    exibir_ajuda();
    puts(LINHA_PADRAO);
    pausar(PAUSA_PADRAO);
}

static const ItemMenu ITENS_PRINCIPAL[] = {
    { "Pontos de Entrega", menu_pontos_entrega },
    { "Pedidos",           menu_pedidos },
    { "Histórico",         menu_historico },
    { "Relatórios",        menu_relatorios },
    { "Ajuda",             menu_ajuda }
};

void executar_menu(const char *titulo, const ItemMenu *itens, 
    size_t n, struct Sistema *s) 
{
    if (titulo == NULL || (itens == NULL && n > 0)) {
        return;
    }
    const char *rotulo_saida = (itens == ITENS_PRINCIPAL)? "Sair" : "Voltar";

    for (;;) {
        if (entrada_fim_de_entrada()) return;

        exibir_cabecalho(titulo);
        for (size_t i = 0; i < n; i++) {
            printf("%zu - %s\n", i + 1, itens[i].rotulo);
        }
        printf("0 - %s\n", rotulo_saida);
        puts(LINHA_PADRAO);

        exibir_prompt();
        int opcao;
        ErroEntrada erro = ENTRADA_OK;
        if (!ler_int(&opcao, &erro)) {
            if (erro == ENTRADA_FIM) return;
            avisar_erro_entrada("opção", erro);
            pausar(PAUSA_PADRAO);
            continue;
        }

        if (opcao == 0) {
            return;
        }

        if (opcao > 0 && (size_t)opcao <= n) {
            const ItemMenu *item = &itens[opcao - 1];
            if (item->acao != NULL) {
                item->acao(s);
            } else {
                exibir_placeholder();
            }
            continue;
        }

        fprintf(stderr, "[AVISO] Opção inválida. ");
        pausar(PAUSA_PADRAO);
    }
}

void iniciar_menu(struct Sistema *s) {
    executar_menu("Menu Principal", ITENS_PRINCIPAL,
        NUM_ITENS(ITENS_PRINCIPAL), s);
}
