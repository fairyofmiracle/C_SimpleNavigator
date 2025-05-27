.PHONY: clean build
TARGET = Navigator

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic -lncurses

EXTRA_LIBS = -l:../algorithm/s21_graph_algorithms.a -l:../graph/s21_graph.a \
-l:../stack/s21_stack.a -l:../queue/s21_queue.a

build: $(TARGET)

$(TARGET): *.c *.h
	@$(CC) -o $(TARGET) *.c $(LIB_F) $(CFLAGS) -L. $(EXTRA_LIBS)

valgrind_test: test
	@valgrind --tool=memcheck --leak-check=yes --quiet ./test

cppcheck:
	@cppcheck --enable=all --suppress=missingIncludeSystem *.c

clean:
	@rm -f $(TARGET) *.dot