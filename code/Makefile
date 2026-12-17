CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
CORE_SRC := src/utils.c \
            src/sorting_basic.c \
            src/sorting_advanced.c \
            src/searching.c \
            src/linked_list.c \
            src/stack_queue.c \
            src/bst.c

APP_BIN  := build/ctdl_app
TEST_BIN := build/test_all

.PHONY: all app test run clean

all: app test

build:
	mkdir -p build

app: build
	$(CC) $(CFLAGS) $(CORE_SRC) src/main.c -o $(APP_BIN)

test: build
	$(CC) $(CFLAGS) $(CORE_SRC) tests/test_all.c -o $(TEST_BIN)
	./$(TEST_BIN)

run: app
	./$(APP_BIN)

clean:
	rm -rf build
