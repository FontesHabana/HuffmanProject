CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude
TEST_CFLAGS ?= $(CFLAGS) -Itests/include

TARGET = huffman
INSTALL_PATH = /usr/local/bin

TEST_HUFFMAN = test_huffman_runner
TEST_BIT_IO = test_bit_io_runner
TEST_ARCHIVE = test_archive_runner
TEST_DEARCHIVE = test_dearchive_runner
TEST_CLI = test_cli_runner

.PHONY: all test clean install uninstall

all:
	@echo "Build complete."

# Ejecuta los runners bajo Valgrind
test: $(TEST_HUFFMAN) $(TEST_BIT_IO) $(TEST_ARCHIVE) $(TEST_DEARCHIVE) $(TEST_CLI)
	mkdir -p tests/assets
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_HUFFMAN)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_BIT_IO)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_ARCHIVE)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_DEARCHIVE)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_CLI)



$(TEST_HUFFMAN): src/huffman.c tests/src/unity.c tests/src/test_huffman.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_BIT_IO): src/bit_io.c tests/src/unity.c tests/src/test_bit_io.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_ARCHIVE): src/archive.c src/huffman.c src/bit_io.c tests/src/unity.c tests/src/test_archive.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_DEARCHIVE): src/dearchive.c src/archive.c src/huffman.c src/bit_io.c tests/src/unity.c tests/src/test_dearchive.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_CLI): src/cli.c tests/src/unity.c tests/src/test_cli_runner.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

install:
	@echo "Installing $(TARGET) to $(INSTALL_PATH)..."

uninstall:
	@echo "Removing $(TARGET) from $(INSTALL_PATH)..."

clean:
	rm -f $(TARGET) $(TEST_HUFFMAN) $(TEST_BIT_IO) $(TEST_ARCHIVE) $(TEST_DEARCHIVE) $(TEST_CLI)