LIB_TARGET = s21_graph.a

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
GCOV_CFLAGS = --coverage
CHECK_FLAGS = -lcheck -lsubunit -lm

LIB_C = graph_lib.c
TESTS_C = $(wildcard *_test.c)
LIB_OBJECTS = $(LIB_C:.c=.o)
TEST_OBJECTS = $(TESTS_C:.c=.o)

.PHONY: all clean style check_style gcov_report test build

all: build test

build: $(LIB_TARGET)

$(LIB_TARGET): $(LIB_OBJECTS)
	@ar -rcs $@ $^ \
	&& echo "Build library graph: OK"
	@rm -f $(LIB_OBJECTS)

$(LIB_OBJECTS): $(LIB_C)
	@$(CC) -c $< $(CFLAGS)

test: $(LIB_TARGET) $(TEST_OBJECTS)
	@$(CC) -o $@ $(TEST_OBJECTS) -L. -l:$(LIB_TARGET) $(CHECK_FLAGS) $(GCOV_CFLAGS)
	@./test

$(TEST_OBJECTS): $(TESTS_C)
	@$(CC) -c $< $(CFLAGS) $(GCOV_CFLAGS)

clean:
	@rm -rf *.o *.txt *.dot *.gcda *.gcno
	@rm -rf test $(LIB_TARGET)

valgrind_test: test
	@valgrind --tool=memcheck --leak-check=yes --show-leak-kinds=all ./test

my_cppcheck_all:
	@cppcheck --enable=all --suppress=missingIncludeSystem .

style:
	@find . -name "*.c" -exec clang-format -i {} +
	@find . -name "*.h" -exec clang-format -i {} +

style_check:
	@find . -name "*.c" -exec clang-format -n {} +
	@find . -name "*.h" -exec clang-format -n {} +