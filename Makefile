CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude

TARGET = huffman
INSTALL_PATH = /usr/local/bin

.PHONY: all test clean install uninstall

all:
	@echo "Build step: ready for source files."

test:
	@echo "Test step: ready for automated test runner."

install:
	@echo "Installing $(TARGET) to $(INSTALL_PATH)..."

uninstall:
	@echo "Removing $(TARGET) from $(INSTALL_PATH)..."

clean:
	@echo "Cleaning build artifacts..."