CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude
VALGRIND ?= valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1

TARGET = huffman
TEST_TARGET = run_tests
INSTALL_PATH = /usr/local/bin

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
TEST_DIR = tests

# Archivos fuente de la aplicación principal
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# Archivos para tests (todos los fuentes excepto main.c, más los archivos de tests)
TEST_SRCS = $(wildcard $(TEST_DIR)/*.c) $(wildcard $(TEST_DIR)/src/*.c)
TEST_OBJS = $(filter-out $(OBJ_DIR)/main.o, $(OBJS))

.PHONY: all clean test install uninstall

all: $(TARGET)

# Compilación del binario principal
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Compilación de objetos individuales
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Target para correr tests con Valgrind
test: $(TARGET)
	@if [ -d "$(TEST_DIR)" ] && [ -n "$$(ls -A $(TEST_DIR)/*.c 2>/dev/null)" ]; then \
		$(CC) $(CFLAGS) -I$(TEST_DIR)/include $(TEST_SRCS) $(TEST_OBJS) -o $(TEST_TARGET); \
		$(VALGRIND) ./$(TEST_TARGET); \
	else \
		echo "No test files found in $(TEST_DIR)/ yet. Skipping execution."; \
	fi

# Instalación del ejecutable en el sistema
install: $(TARGET)
	install -d $(INSTALL_PATH)
	install -m 755 $(TARGET) $(INSTALL_PATH)

# Desinstalación del ejecutable
uninstall:
	rm -f $(INSTALL_PATH)/$(TARGET)

# Limpieza de artefactos generados (no desinstala el programa)
clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TEST_TARGET)