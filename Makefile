CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude
TEST_CFLAGS ?= $(CFLAGS) -Itests/include

TARGET = huffman
TEST_TARGET = test_runner

.PHONY: all test clean

all:
	@echo "Build complete."

# Compila y corre el binario de test bajo valgrind
test: $(TEST_TARGET)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_TARGET)

$(TEST_TARGET): src/huffman.c tests/src/unity.c tests/src/test_huffman.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

clean:
	rm -f $(TARGET) $(TEST_TARGET)