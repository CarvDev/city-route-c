# CityRoute C

**Sistema de Logística Urbana e Gerenciamento de Pedidos**

Projeto do Semestre — Disciplina de Estrutura de Dados
Universidade Estadual de Santa Cruz (UESC) · Curso de Ciência da Computação · Semestre 2026.2
Professora: Luenne Nailam

## 1. Sobre o projeto

O **CityRoute C** é um sistema modular, escrito em **C11**, que simula uma central de distribuição urbana. Ele recebe pedidos de entrega, organiza a ordem de atendimento por prioridade, localiza os pontos de destino e mantém um histórico das entregas processadas, além de gerar relatórios ordenados e comparar o desempenho de algoritmos de ordenação.

Cada módulo utiliza a estrutura de dados mais adequada à operação que realiza:

| Estrutura / Técnica | Aplicação no sistema |
|---------------------|----------------------|
| Árvore Binária de Busca (BST) | Cadastro, exclusão, busca e percurso em-ordem dos pontos de entrega |
| Heap Binário Mínimo | Fila de prioridade dos pedidos pendentes (com desempate FIFO) |
| Lista Simplesmente Encadeada (início e fim) | Histórico de pedidos despachados com inserção O(1) ao final |
| Recursividade | Inserção, busca, exclusão, percurso em-ordem e liberação na BST |
| Insertion Sort (O(n²)) | Algoritmo quadrático utilizado na comparação de desempenho |
| Merge Sort (O(n log n)) | Ordenação dos relatórios e comparação de desempenho |

## 2. Entidades

**Ponto de Entrega (`PontoEntrega`)**

- `id_ponto` (`int`): código único na BST
- `nome_local` (`char[100]`): bairro ou localidade
- `latitude`, `longitude` (`double`): coordenadas geográficas

**Pedido de Entrega (`Pedido`)**

- `cod_rastreio` (`int`): identificador único do pedido
- `prioridade` (`int`): `1` = Expressa, `2` = VIP, `3` = Convencional
- `ordem_chegada` (`unsigned long`): contador incremental (desempate FIFO)
- `peso` (`float`): peso em kg
- `id_destino` (`int`): código de um ponto cadastrado na BST
- `valor` (`float`): valor monetário do pedido

## 3. Funcionalidades

### Módulo 1 — Pontos de Entrega (BST)

- **RF01** – Cadastrar ponto (sem códigos duplicados)
- **RF02** – Buscar ponto por código
- **RF03** – Listar pontos em ordem crescente (percurso *in-order*)
- **RF03.1** – Excluir ponto (folha, 1 filho, 2 filhos); bloqueado se houver pedidos pendentes vinculados

### Módulo 2 — Pedidos (Heap Binário Mínimo)

- **RF04** – Inserir pedido (valida se `id_destino` existe na BST)
- **RF05** – Consultar próximo pedido sem removê-lo
- **RF06** – Processar despacho (remove o topo do heap e registra no histórico com tratamento de falhas)
- **RF07** – Exibir pedidos pendentes (conforme a disposição interna do heap)

Regra de prioridade: Expressa (`1`) > VIP (`2`) > Convencional (`3`). Empate resolvido por FIFO (menor `ordem_chegada` primeiro).

### Módulo 3 — Histórico (Lista Simplesmente Encadeada)

- **RF08** – Registrar pedido processado ao final da lista em O(1)
- **RF09** – Consultar histórico completo
- **RF10** – Buscar pedido no histórico por código de rastreio

### Módulo 4 — Relatórios, Carga de Dados e Ordenação

- **RF11** – Gerar relatório ordenado com **Merge Sort** (por código de rastreio ou valor), sobre **cópia** independente do histórico
- **RF12** – Comparar **Insertion Sort** (O(n²)) × **Merge Sort** (O(n log n)): tempo (`<time.h>`), número de comparações e número de movimentações para N = 100, 1.000 e 10.000
- **RF13** – Carga inicial automatizada com pontos e pedidos de teste

## 4. Estrutura do projeto

```text
.
├── .github/
│   └── workflows/
│       └── build.yml        # CI: recusa PR com erros/warnings
├── include/                 # Cabeçalhos (.h)
│   ├── bst.h
│   ├── entrada.h
│   ├── heap.h
│   ├── historico.h
│   ├── menu.h
│   ├── ordenacao.h
│   ├── pedido.h
│   ├── relatorio.h
│   ├── sistema.h
│   ├── tipos.h
│   ├── ui_historico.h
│   ├── ui_pedido.h
│   ├── ui_ponto.h
│   ├── ui_relatorio.h
│   └── utils.h
├── src/                     # Implementações (.c)
│   ├── bst.c
│   ├── entrada.c
│   ├── heap.c
│   ├── historico.c
│   ├── main.c
│   ├── menu.c
│   ├── ordenacao.c
│   ├── pedido.c
│   ├── relatorio.c
│   ├── sistema.c
│   ├── ui_historico.c
│   ├── ui_pedido.c
│   ├── ui_ponto.c
│   └── ui_relatorio.c
├── tests/                   # Testes unitários
│   ├── test_bst.c
│   ├── test_heap.c
│   ├── test_historico.c
│   ├── test_ordenacao.c
│   └── test_relatorio.c
├── .gitignore
├── AGENTS.md
├── LICENSE                  # Licença MIT
├── Makefile                 # Compilação, testes e limpeza
└── README.md
```
## 5. Compilação, execução e CI

**Requisitos:** compilador C com suporte a C11 (GCC ou Clang recomendados).

### Makefile

O projeto inclui um `Makefile` compatível com GNU Make. O alvo padrão é `all`.

| Alvo | Descrição | Saída |
|------|-----------|-------|
| `all` (padrão) | Compila o programa principal com otimização (`-O2`) e `-DNDEBUG` | `cityroute` |
| `debug` | Compila com depuração (`-g -O0 -UNDEBUG`) e ASan/UBSan | `cityroute_debug` |
| `test` | Compila e executa toda a suíte de testes | binários em `tests/bin/` |
| `test-bst` | Compila e executa o teste da BST | `tests/bin/test_bst` |
| `test-heap` | Compila e executa o teste do heap | `tests/bin/test_heap` |
| `test-historico` | Compila e executa o teste do histórico | `tests/bin/test_historico` |
| `test-ordenacao` | Compila e executa o teste de ordenação | `tests/bin/test_ordenacao` |
| `test-relatorio` | Compila e executa o teste de relatórios | `tests/bin/test_relatorio` |
| `clean` | Remove `build/`, `tests/bin/`, `cityroute` e `cityroute_debug` | — |
| `help` | Exibe a lista de alvos | — |

```bash
make            # equivale a make all
make debug
make test
make test-bst
make clean
make help
```

As compilações usam `-std=c11 -Wall -Wextra -pedantic -Werror -Iinclude`. Os objetos e arquivos de dependência ficam em `build/obj/` (release) e `build/debug/` (debug), permitindo recompilação incremental. Os testes são compilados com `-g -O0 -UNDEBUG -fsanitize=address,undefined`, sem `NDEBUG`, para manter os `assert` ativos.

As variáveis `CC` (padrão `gcc`), `CFLAGS` (padrão `-O2`), `LDFLAGS`, `LDLIBS`, `DEBUG_CFLAGS` e `DEBUG_LDFLAGS` podem ser sobrescritas na linha de comando. Por exemplo:

```bash
make CC=clang CFLAGS="-O3"
```

### Compilação Manual

#### Programa principal

```bash
gcc -Wall -Wextra -pedantic -std=c11 -Iinclude src/*.c -o cityroute
./cityroute
```

O programa deve compilar **sem warnings**. Para verificar vazamentos e acessos inválidos de memória:

```bash
valgrind --leak-check=full ./cityroute
# ou com sanitizers:
gcc -Wall -Wextra -pedantic -std=c11 -fsanitize=address,undefined -g -Iinclude src/*.c -o cityroute
./cityroute
```

#### Testes unitários

Os testes devem ser compilados **sem** a macro `NDEBUG` (`-UNDEBUG`) para manter todas as asserções (`assert`) ativas:

```bash
mkdir -p tests/bin
F="-Wall -Wextra -pedantic -std=c11 -Werror -g -O0 -UNDEBUG -fsanitize=address,undefined -Iinclude"

# Bst
gcc $F tests/test_bst.c src/bst.c -o tests/bin/test_bst

# Heap
gcc $F tests/test_heap.c src/heap.c -o tests/bin/test_heap

# Histórico
gcc $F tests/test_historico.c src/historico.c src/pedido.c -o tests/bin/test_historico

# Ordenação
gcc $F tests/test_ordenacao.c src/ordenacao.c -o tests/bin/test_ordenacao

# Relatórios
gcc $F tests/test_relatorio.c src/ordenacao.c src/relatorio.c src/historico.c src/pedido.c -o tests/bin/test_relatorio

# Execução dos testes
tests/bin/test_bst
tests/bin/test_heap
tests/bin/test_historico
tests/bin/test_ordenacao
tests/bin/test_relatorio
```

### Integração Contínua (GitHub Actions)

O repositório conta com o workflow `.github/workflows/build.yml`, executado automaticamente sempre que um **Pull Request** é aberto ou atualizado. Caso a compilação gere qualquer erro ou *warning*, o Pull Request é recusado automaticamente.

## 6. Guia de uso

Após compilar (seção 5), execute `./cityroute`. O programa abre no **Menu Principal**:

```text
1 - Pontos de Entrega
2 - Pedidos
3 - Histórico
4 - Relatórios
5 - Ajuda
0 - Sair
```

Digite o número da opção e pressione `ENTER`. Em qualquer submenu, `0` volta ao menu principal; no menu principal, `0` encerra o programa e libera a memória. Após cada operação, a mensagem `Pressione ENTER para continuar...` exige um `ENTER` extra. Quando uma listagem tem mais de 30 itens, ela é gravada em `dados/` e exibida com `more` ou `less`, conforme a disponibilidade do sistema; nesse caso, a pausa extra é omitida. Se nenhum paginador estiver disponível, o programa informa o arquivo gerado e mantém a pausa. Opções inválidas exibem um aviso e retornam ao menu. Se a entrada padrão for encerrada (`Ctrl+D`), o programa avisa e finaliza sem entrar em loop.

### Como usar o paginador

Quando a listagem é aberta em `more` ou `less`:

- **Descer:** seta para baixo, `Page Down`, `ESPAÇO` ou `ENTER`.
- **Subir:** seta para cima ou `Page Up`. Esse recurso nem sempre está disponível, especialmente no `more`.
- **Sair:** pressione `q` para encerrar o paginador e voltar ao menu.

Se nenhum paginador estiver disponível, o arquivo permanece em `dados/` para ser aberto manualmente.

### Fluxo recomendado

1. Cadastre pontos de entrega (módulo 1): um pedido só é aceito se o `id_destino` existir.
2. Insira pedidos (módulo 2): a fila atende primeiro a menor prioridade numérica (Expressa `1` > VIP `2` > Convencional `3`), com desempate por ordem de chegada (FIFO).
3. Processe o despacho (módulo 2, opção `3`) para remover o pedido do heap e registrá-lo no histórico.
4. Consulte o histórico (módulo 3) e gere relatórios ou compare algoritmos (módulo 4).

### Dados digitados

| Campo | Formato e validação |
|-------|---------------------|
| Opções, IDs, códigos e prioridade | Inteiros, um por linha; prioridade aceita somente `1`, `2` ou `3` |
| Nome do local | Texto não vazio de até 99 caracteres (aceita acentos) |
| Latitude e longitude | Números decimais finitos, com `.` ou `,` como separador (ex.: `-14.8167` ou `-14,8167`) |
| Peso (kg) | Decimal finito maior que `0` |
| Valor (R$) | Decimal finito maior ou igual a `0` |
| Código de rastreio | Inteiro único: não pode repetir entre pendentes nem no histórico |

### Módulo 1 — Pontos de Entrega

| Opção | Entradas | Resultado |
|-------|----------|-----------|
| `1` Cadastrar ponto | `ID do ponto`, `Nome do local`, `Latitude`, `Longitude` | Insere na BST; ID repetido é recusado |
| `2` Buscar ponto por código | `ID do ponto` | Exibe ID, nome e coordenadas, ou aviso de não encontrado |
| `3` Listar pontos em ordem | — | Percurso *in-order*: IDs em ordem crescente |
| `4` Excluir ponto | `ID do ponto` | Remove o nó; recusado se houver pedido pendente com esse destino |

### Módulo 2 — Pedidos

| Opção | Entradas | Resultado |
|-------|----------|-----------|
| `1` Inserir pedido | `Código de rastreio`, `Prioridade`, `ID do destino`, `Peso (kg)`, `Valor (R$)` | Entra no heap se o destino existir e o rastreio for único |
| `2` Consultar próximo pedido | — | Mostra o topo do heap sem removê-lo |
| `3` Processar despacho | — | Remove o topo e o registra no histórico; se o registro falhar, o pedido permanece pendente |
| `4` Exibir pedidos pendentes | — | Mostra a disposição interna do heap (que não é a ordem de despacho) |

### Módulo 3 — Histórico

| Opção | Entradas | Resultado |
|-------|----------|-----------|
| `1` Consultar histórico completo | — | Lista somente os pedidos já despachados |
| `2` Buscar pedido por código de rastreio | `Código de rastreio` | Exibe o pedido ou aviso de não encontrado |

### Módulo 4 — Relatórios

| Opção | Entradas | Resultado |
|-------|----------|-----------|
| `1` Relatório ordenado | Critério: `1` por rastreio ou `2` por valor | Lista o histórico ordenado com Merge Sort, sem alterá-lo |
| `2` Comparar algoritmos de ordenação | Critério: `1` por rastreio ou `2` por valor | Mostra tempo, comparações e movimentações de Insertion Sort e Merge Sort sobre o histórico atual |
| `3` Carga inicial automatizada | Confirmação `S/N` (se já houver dados) e quantidade: `1` = 100, `2` = 1.000, `3` = 10.000 | **Apaga os dados atuais** e gera `N` pontos e `2N` pedidos, dos quais `N` já são despachados |

A carga é a forma mais rápida de preparar a comparação do RF12: com `1` = 100, por exemplo, o histórico passa a ter exatamente 100 pedidos.

### Manual de ajuda

O manual com uso, opções, módulos, navegação e regras de entrada pode ser consultado de duas formas:

- **Pelo menu interativo:** escolha `5 - Ajuda` no Menu Principal. O texto é exibido e, após o `ENTER` da pausa, o menu principal retorna.
- **Pela linha de comando:** sem abrir o menu, execute:

```bash
./cityroute --help
./cityroute -h
```

As duas opções de linha de comando terminam com código de saída `0`. Qualquer outro argumento (ou quantidade inválida de argumentos) exibe uma mensagem de erro, terminando com código `1`. Sem argumentos, o programa inicia normalmente.

## 7. Requisitos técnicos

- **C11** (ISO/IEC 9899:2011), modularizado em arquivos `.h` e `.c`
- Alocação dinâmica obrigatória; **proibido** usar vetores estáticos para estruturas dinâmicas
- Toda memória alocada deve ser liberada (ao remover nós e ao encerrar o programa)
- BST com nós encadeados e operações **recursivas** (inserção, busca, remoção, percurso e liberação)
- Heap binário mínimo e algoritmos de ordenação implementados pelos próprios estudantes
- Validação rigorosa de entradas, ponteiros nulos, overflow numérico e falhas de alocação
- *Segmentation Fault* resulta em penalização
- Cada função declarada em `.h` deve ter comentário com a **complexidade temporal no pior caso**. Exemplo (`include/bst.h`):

```c
/*
 * Realiza a busca recursiva de um ponto de entrega pelo seu id_ponto.
 * Explora as propriedades da BST (menores a esquerda, maiores a direita).
 * Retorna ponteiro constante para o no correspondente ou NULL se nao existir.
 *
 * O(n) pior: busca recursiva por id_ponto.
 */
const NoBST *bst_buscar(const NoBST *raiz, int id_ponto);
```

## 8. Etapas e avaliação

| Etapa | Data | Entrega | Peso |
|-------|------|---------|------|
| 1. Modelagem e TADs | 23/11 | PDF com requisitos, protótipo das structs e arquivos `.h` com complexidades comentadas | 15% |
| 2. Implementação e Integração | 03/12 | Código-fonte funcional e modularizado com menu interativo integrando BST, Heap e Histórico | 45% |
| 3. Testes, Relatório e Defesa Oral | 07/12 | Testes unitários, relatório técnico em PDF e apresentação no laboratório com perguntas individuais | 40% |

## 9. Análise de desempenho

### Por Rastreio

| N | Algoritmo | Tempo (s) | Comparações | Movimentações |
| --- | --- | --- | --- | --- |
| 100 | Insertion Sort (O(n²)) | 0,000026 | 2.598 | 2.702 |
| 100 | Merge Sort (O(n log n)) | 0,000022 | 542 | 1.344 |
| 1.000 | Insertion Sort (O(n²)) | 0,001944 | 249.741 | 250.746 |
| 1.000 | Merge Sort (O(n log n)) | 0,000243 | 8.706 | 19.952 |
| 10.000 | Insertion Sort (O(n²)) | 0,200872 | 25.009.707 | 25.019.715 |
| 10.000 | Merge Sort (O(n log n)) | 0,003153 | 120.457 | 267.232 |

### Por Valor

| N | Algoritmo | Tempo (s) | Comparações | Movimentações |
| --- | --- | --- | --- | --- |
| 100 | Insertion Sort (O(n²)) | 0,000026 | 2.577 | 2.680 |
| 100 | Merge Sort (O(n log n)) | 0,000020 | 542 | 1.344 |
| 1.000 | Insertion Sort (O(n²)) | 0,002053 | 251.332 | 252.337 |
| 1.000 | Merge Sort (O(n log n)) | 0,000228 | 8.707 | 19.952 |
| 10.000 | Insertion Sort (O(n²)) | 0,201527 | 25.007.960 | 25.017.967 |
| 10.000 | Merge Sort (O(n log n)) | 0,003249 | 120.461 | 267.232 |

### Ambiente de Execução e Compilação

* **Host:** Aspire A515-51G V1.21
* **Sistema Operacional:** Arch Linux x86_64
* **Kernel:** Linux 7.2.8-1-cachyos-bore
* **Processador (CPU):** Intel(R) Core(TM) i5-8250U (8 threads) @ 3.40 GHz
* **Temperatura Média:** 52.0°C
* **Perfil de Energia:** Modo desempenho do `tlp` ativo, com poucos processos abertos em primeiro plano durante a bateria de benchmarks.
* **Versão do GCC:** 16.2.1 (20260810)
* **Comando de Compilação:**

  ```bash
  gcc -Wall -Wextra -pedantic -std=c11 -Iinclude src/*.c -DNDEBUG -O3 -o cityroute
  ```

### Síntese Comparativa e Conclusões

1. **Complexidade Assintótica na Prática:**
   * O **Insertion Sort** confirmou sua complexidade de caso médio Θ(N²): ao multiplicar N por 10 (de 100 → 1000 → 10000), o número de comparações e o tempo de execução escalaram por um fator próximo a 100× em cada salto.
   * O **Merge Sort** manteve o comportamento Θ(N log N), apresentando crescimento quase linear e altamente previsível.

2. **Determinismo nas Movimentações:**
   * Observa-se que o número de movimentações do **Merge Sort** é estritamente determinístico e invariante em relação à distribuição inicial dos dados para um mesmo tamanho de entrada, pois a árvore de recursão e as cópias dos subvetores auxiliares ocorrem independentemente da ordenação prévia.

3. **Impacto do Critério de Ordenação (Rastreio vs. Valor):**
   * O **Insertion Sort** apresentou tempos ligeiramente superiores no critério *Por Valor* em comparação ao critério *Por Rastreio* para N=1000 e N=10000.
   * O **Merge Sort** mostrou-se altamente resiliente à variação do critério, mantendo tempos praticamente idênticos em ambos os cenários.

## 10. Checklist

### Etapa 1: Modelagem e TADs (15% da Nota) - 23/11

- [x] Documento em PDF com o levantamento de requisitos
- [x] Complexidade comentada em todas as funções dos `.h`
- [x] Protótipo das structs e outros tipos de dados derivados

### Etapa 2: Implementação e Integração (45% da Nota) - 03/12

- [x] BST: inserir, buscar, listar (*in-order*), excluir (3 casos) e liberar, tudo recursivo
- [x] Exclusão de ponto bloqueada se houver pedidos pendentes
- [x] Heap com prioridade + desempate FIFO
- [x] Validação de `id_destino` ao inserir pedido
- [x] Despacho de pedidos (extração do heap + registro seguro no histórico)
- [x] Histórico com registro, listagem e busca por código
- [x] Ordenação O(n²) e O(n log n) sobre cópias dos dados
- [x] Carga automática de dados de teste

### Etapa 3: Testes, Relatório e Defesa Oral (40% da Nota) - 07/12

- [x] Suíte completa de testes unitários
  - [x] Teste unitário: BST
  - [x] Teste unitário: Heap
  - [x] Teste unitário: Histórico
  - [x] Teste unitário: Ordenação
  - [x] Teste unitário: Relatórios
- [x] Sem warnings, sem segfaults, sem vazamentos de memória
  - [x] Validado no teste geral interativo
  - [x] Validado nos testes unitários
- [x] Manual de uso e execução no `README.md`
- [ ] Relatório técnico em PDF
- [x] Comparação de algoritmos para N = 100, 1.000 e 10.000 documentada
- [ ] Demonstração prática no laboratório com perguntas individuais para os membros da equipe

### Opcionais

- [ ] QA interno
- [x] Makefile ou CMake
  - [x] Compilação padrão otimizada (`all`)
  - [x] Compilação de depuração (`debug`)
  - [x] Testes individuais (`test-bst`, `test-heap`, `test-historico`, `test-ordenacao`, `test-relatorio`)
  - [x] Alvo agregador de testes (`test`)
  - [x] Limpeza (`clean`)
- [x] Manual em CLI com `--help`
- [x] Detalhar feedback e mensagens de erro
- [ ] Interface gráfica

## 11. Autoria

- Amanda Cardoso Lopes ([4mandaCardoso](https://github.com/4mandaCardoso))
- André Felipe Oliveira Xavier ([Felipzzk](https://github.com/Felipzzk))
- Arthur de Carvalho Lima ([CarvDev](https://github.com/CarvDev))
- Rafael Mota Freitas ([rafaelmotafreitas](https://github.com/rafaelmotafreitas))

## 12. Licença

Este projeto está licenciado sob a [**MIT License**](LICENSE).
