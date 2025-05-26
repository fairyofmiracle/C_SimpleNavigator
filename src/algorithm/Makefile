.PHONY: all clean s21_stack.a build test gcov_report

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
GCOV_FLAGS = --coverage
AR = ar
ARFLAGS = rcs
CHECK_LIBS = -lcheck -lm -lsubunit

LIB_NAME = s21_queue.a
LIB_TEST_NAME = s21_stack_queue.a

LIB_DIR = code
TEST_DIR = test
# BUILD_DIR = build

LIB_F = $(wildcard $(LIB_DIR)/*.c)
TEST_F = $(wildcard $(TEST_DIR)/*.c)


build: $(LIB_NAME)

$(LIB_NAME):
	$(CC) -c $(LIB_F) $(CFLAGS)
	$(AR) $(ARFLAGS) $(LIB_NAME) *.o
	rm -f *.o

$(LIB_TEST_NAME):
	$(CC) -c $(LIB_F) $(CFLAGS) $(GCOV_FLAGS)
	$(AR) $(ARFLAGS) $(LIB_TEST_NAME) *.o
	rm -f *.o

test: $(LIB_TEST_NAME)
	$(CC) $(CFLAGS) -c $(TEST_F)
	$(CC) $(CFLAGS) -o test *.o -L. -l:$(LIB_TEST_NAME) $(CHECK_LIBS) $(GCOV_FLAGS)
	./test

valgrind_test: test
	valgrind --tool=memcheck --leak-check=yes --quiet ./test

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem *.c

clean:
	rm -f $(LIB_NAME) $(LIB_TEST_NAME) test *.gcno *.gcda *.o coverage.info