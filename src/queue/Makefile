.PHONY: all clean s21_queue.a build test gcov_report

CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
GCOV_FLAGS = --coverage
AR = ar
ARFLAGS = rcs
CHECK_LIBS = -lcheck -lm -lsubunit
SRC = queue.c
OBJ = queue.o

LIB_NAME = s21_queue.a
HEADER = queue.h


all: $(LIB_NAME)

$(LIB_NAME): $(OBJ)
	$(AR) $(ARFLAGS) $(LIB_NAME) $(OBJ)
	rm -f $(OBJ)

build: $(LIB_NAME)

queue.o: queue.c $(HEADER)
	$(CC) $(CFLAGS) -c queue.c


test: clean $(LIB_NAME) test.c
	$(CC) $(CFLAGS) -o test test.c -L. -l:$(LIB_NAME) $(CHECK_LIBS)
	./test

gcov_report: clean $(SRC) test.c
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $(SRC)
	$(AR) $(ARFLAGS) $(LIB_NAME) $(OBJ)
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -o test test.c -L. -l:$(LIB_NAME) $(CHECK_LIBS)
	./test
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report
	rm -f $(OBJ) *.gcno *.gcda coverage.info
	@echo "Coverage report generated in coverage_report/index.html"



valgrind_test: test
	valgrind --tool=memcheck --leak-check=yes ./test

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(SRC) test.c


clean:
	rm -f $(LIB_NAME) test *.gcno *.gcda *.o coverage.info
	rm -rf coverage_report
