CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude
TEST_CFLAGS ?= $(CFLAGS) -Itests/include

TARGET = huffman
TEST_BIT_IO = test_bit_io_runner

.PHONY: all test clean

all:
	@echo "Build complete."

test: $(TEST_HUFFMAN) $(TEST_BIT_IO)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_BIT_IO)


$(TEST_BIT_IO): src/bit_io.c tests/src/unity.c tests/src/test_bit_io.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

clean:
	rm -f $(TARGET) $(TEST_HUFFMAN) $(TEST_BIT_IO)