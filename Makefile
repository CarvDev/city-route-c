CC = gcc
STD = -std=c11
WARN = -Wall -Wextra -pedantic
CPPFLAGS += -Iinclude
CFLAGS ?= -O2
RELEASE_CFLAGS = -DNDEBUG
LDFLAGS ?=
LDLIBS ?=

COMMON_CFLAGS = $(STD) $(WARN) $(CPPFLAGS) -Werror

TARGET = cityroute
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
SRCS = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)
OBJS = $(SRCS:src/%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

DEBUG_TARGET = cityroute_debug
DEBUG_OBJ_DIR = $(BUILD_DIR)/debug
DEBUG_CFLAGS ?= -g -O0 -UNDEBUG -fsanitize=address,undefined
DEBUG_LDFLAGS ?= -fsanitize=address,undefined
DEBUG_OBJS = $(SRCS:src/%.c=$(DEBUG_OBJ_DIR)/%.o)
DEBUG_DEPS = $(DEBUG_OBJS:.o=.d)

TEST_BIN = tests/bin
TEST_CFLAGS = $(COMMON_CFLAGS) -g -O0 -UNDEBUG -fsanitize=address,undefined
TEST_LDFLAGS = -fsanitize=address,undefined
TEST_TARGETS = test-bst test-heap test-historico test-ordenacao test-relatorio

.PHONY: all debug test $(TEST_TARGETS) clean help

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: src/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(COMMON_CFLAGS) $(CFLAGS) $(RELEASE_CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

debug: $(DEBUG_TARGET)

$(DEBUG_TARGET): $(DEBUG_OBJS)
	$(CC) $(DEBUG_LDFLAGS) $^ -o $@ $(LDLIBS)

$(DEBUG_OBJ_DIR)/%.o: src/%.c $(HEADERS) | $(DEBUG_OBJ_DIR)
	$(CC) $(COMMON_CFLAGS) $(DEBUG_CFLAGS) -MMD -MP -c $< -o $@

-include $(DEBUG_DEPS)

test: $(TEST_TARGETS)

$(TEST_TARGETS): test-%: $(TEST_BIN)/test_%
	@./$(TEST_BIN)/test_$*

$(TEST_BIN)/test_bst: tests/test_bst.c src/bst.c $(HEADERS) | $(TEST_BIN)
	$(CC) $(TEST_CFLAGS) tests/test_bst.c src/bst.c -o $@ $(TEST_LDFLAGS)

$(TEST_BIN)/test_heap: tests/test_heap.c src/heap.c $(HEADERS) | $(TEST_BIN)
	$(CC) $(TEST_CFLAGS) tests/test_heap.c src/heap.c -o $@ $(TEST_LDFLAGS)

$(TEST_BIN)/test_historico: tests/test_historico.c src/historico.c src/pedido.c $(HEADERS) | $(TEST_BIN)
	$(CC) $(TEST_CFLAGS) tests/test_historico.c src/historico.c src/pedido.c -o $@ $(TEST_LDFLAGS)

$(TEST_BIN)/test_ordenacao: tests/test_ordenacao.c src/ordenacao.c $(HEADERS) | $(TEST_BIN)
	$(CC) $(TEST_CFLAGS) tests/test_ordenacao.c src/ordenacao.c -o $@ $(TEST_LDFLAGS)

$(TEST_BIN)/test_relatorio: tests/test_relatorio.c src/ordenacao.c src/relatorio.c src/historico.c src/pedido.c $(HEADERS) | $(TEST_BIN)
	$(CC) $(TEST_CFLAGS) tests/test_relatorio.c src/ordenacao.c src/relatorio.c src/historico.c src/pedido.c -o $@ $(TEST_LDFLAGS)

$(OBJ_DIR) $(DEBUG_OBJ_DIR) $(TEST_BIN):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(TEST_BIN) $(TARGET) $(DEBUG_TARGET)

help:
	@printf '%s\n' \
		'Uso: make [alvo]' \
		'' \
		'Alvos:' \
		'  all              Compila o programa principal (cityroute)' \
		'  debug            Compila com depuração e sanitizers (cityroute_debug)' \
		'  test             Compila e executa todos os testes' \
		'  test-bst         Compila e executa o teste da BST' \
		'  test-heap        Compila e executa o teste do heap' \
		'  test-historico   Compila e executa o teste do histórico' \
		'  test-ordenacao   Compila e executa o teste de ordenação' \
		'  test-relatorio   Compila e executa o teste de relatórios' \
		'  clean            Remove artefatos gerados' \
		'  help             Exibe esta ajuda'
