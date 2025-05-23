GRAPH_TARGET = s21_graph
ALGORITHM_TARGET = s21_graph_algorithms
QUEUE_TARGET = s21_queue
STACK_TARGET = s21_stack
CLI_TARGET = s21_cli

GRAPH_DIR = graph
QUEUE_DIR = queue
STACK_DIR = stack
ALGORITHM_DIR = algorithm
CLI_DIR = cli


.PHONY: all clean style check_style gcov_report test

all:

$(GRAPH_TARGET):
	@$(MAKE) -s -C $(GRAPH_DIR) $(GRAPH_TARGET)

$(ALGORITHM_TARGET):
	@$(MAKE) -s -C $(QUEUE_DIR) $(QUEUE_TARGET)
	@$(MAKE) -s -C $(STACK_DIR) $(STACK_TARGET)
	# @$(MAKE) -s -C $(ALGORITHM_DIR) $(ALGORITHM_TARGET)

$(CLI_TARGET):
	@$(MAKE) -s -C $(CLI_DIR) $(CLI_TARGET)


#???
run_cli: $(CLI_DIR)/$(CLI_MAZE)
	@./$(BUILD_DIR)/$(CLI_MAZE)

test:
	@$(MAKE) -s -C $(GRAPH_DIR) test
	# @$(MAKE) -s -C $(QUEUE_DIR) test
	# @$(MAKE) -s -C $(STACK_DIR) test
	# @$(MAKE) -s -C $(ALGORITHM_DIR) test

gcov_report: test
	@mkdir -p coverage
	@lcov --capture --directory . --output-file coverage/info.info
	@genhtml coverage/info.info -o coverage/html
	@echo -e "\n\nCoverage report generated at:\n\
	\033[33m Linux - coverage/html/index.html \033[0m\n\
	\033[33m Windows - coverage\html\index.html \033[0m"

clean:
	@$(MAKE) -s -C $(GRAPH_DIR) clean
	# @$(MAKE) -s -C $(QUEUE_DIR) clean
	# @$(MAKE) -s -C $(STACK_DIR) clean
	# @$(MAKE) -s -C $(ALGORITHM_DIR) clean
	# @$(MAKE) -s -C $(CLI_DIR) clean
	@rm -rf coverage

valgrind_test: $(TEST_TARGET)
	@$(MAKE) -s -C $(GRAPH_DIR) valgrind_test
	# @$(MAKE) -s -C $(QUEUE_DIR) valgrind_test
	# @$(MAKE) -s -C $(STACK_DIR) valgrind_test
	# @$(MAKE) -s -C $(ALGORITHM_DIR) valgrind_test

my_cppcheck_all:
	@cppcheck --enable=all --suppress=missingIncludeSystem .

style:
	@find . -name "*.cpp" -exec clang-format -i {} +
	@find . -name "*.h" -exec clang-format -i {} +

style_check:
	@find . -name "*.cpp" -exec clang-format -n {} +
	@find . -name "*.h" -exec clang-format -n {} +

