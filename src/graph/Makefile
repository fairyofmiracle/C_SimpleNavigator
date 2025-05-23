LIB_TARGET = s21_graph
LIB_NAME = s21_graph.a
TEST_TARGET = test

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
GCOV_CFLAGS = --coverage
CHECK_FLAGS = -lcheck -lsubunit -lm

LIB_C = $(wildcard *_lib.c) 
TESTS_C = $(wildcard *_test.c)


.PHONY: all clean style check_style gcov_report test
 
all: $(LIB_TARGET)

$(LIB_TARGET): $(LIB_C)
	@$(CC) -c $^ $(CFLAGS)
	@ar -rcs $(LIB_NAME) *.o \
	&& echo "Build library graph: OK"
	@rm *.o

$(TEST_TARGET): $(LIB_C) $(TESTS_C)
	@$(CC) -c $(LIB_C) $(GCOV_CFLAGS) $(CFLAGS)
	@$(CC) -c $(TESTS_C) $(CHECK_FLAGS) $(CFLAGS)
	@$(CC) -o $@ *.o $(CHECK_FLAGS) $(GCOV_CFLAGS) $(CFLAGS)
	@rm *.o
	@./$@

.IGNORE: $(TEST_TARGET)

clean:
	@rm -rf *.o *.txt *.dot *.gcda *.gcno
	@rm -rf $(TEST_TARGET)

valgrind_test: $(TEST_TARGET)
	@valgrind --tool=memcheck --leak-check=yes --quiet ./$(TEST_TARGET)

my_cppcheck_all:
	@cppcheck --enable=all --suppress=missingIncludeSystem .

style:
	@find . -name "*.cpp" -exec clang-format -i {} +
	@find . -name "*.h" -exec clang-format -i {} +

style_check:
	@find . -name "*.cpp" -exec clang-format -n {} +
	@find . -name "*.h" -exec clang-format -n {} +


