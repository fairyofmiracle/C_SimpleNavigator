MAIN_TARGET = s21_graph

GRAPH_DIR = graph
QUEUE_DIR = queue
STACK_DIR = stack
ALGORITHM_DIR = algorithm
CLI_DIR = cli


.PHONY: all clean style check_style gcov_report

all: 

$(MAIN_TARGET):
	@$(MAKE) -s -C $(GRAPH_DIR) build
	@$(MAKE) -s -C $(QUEUE_DIR) build
	@$(MAKE) -s -C $(STACK_DIR) build
	@$(MAKE) -s -C $(ALGORITHM_DIR) build
	@$(MAKE) -s -C $(CLI_DIR) build

#???
run_cli: $(CLI_DIR)/$(CLI_MAZE)
	@./$(BUILD_DIR)/$(CLI_MAZE)

#???
uninstall:
	@$(MAKE) -s -C maze remove_all
	@$(MAKE) -s -C web_maze uninstall
	@rm -rf $(BUILD_DIR)
	@rm -rf coverage
	@rm -f manual_test/hand_test.out

test:
	@$(MAKE) -s -C $(GRAPH_DIR) test
	@$(MAKE) -s -C $(QUEUE_DIR) test
	@$(MAKE) -s -C $(STACK_DIR) test
	@$(MAKE) -s -C $(ALGORITHM_DIR) test


# ???
gcov_report:
	@$(MAKE) -s -C $(LIB_DIR) gcov_report

# ???
open_gcov_report:
	@$(MAKE) -s -C $(LIB_DIR) open_gcov_report

clean:
	@$(MAKE) -s -C $(GRAPH_DIR) clean
	@$(MAKE) -s -C $(QUEUE_DIR) clean
	@$(MAKE) -s -C $(STACK_DIR) clean
	@$(MAKE) -s -C $(ALGORITHM_DIR) clean
	@$(MAKE) -s -C $(CLI_DIR) clean

valgrind_test: $(TEST_TARGET)
	@$(MAKE) -s -C $(GRAPH_DIR) valgrind_test
	@$(MAKE) -s -C $(QUEUE_DIR) valgrind_test
	@$(MAKE) -s -C $(STACK_DIR) valgrind_test
	@$(MAKE) -s -C $(ALGORITHM_DIR) valgrind_test

my_cppcheck_all:
	@cppcheck --enable=all --suppress=missingIncludeSystem .

style:
	@find . -name "*.[ch]" -exec clang-format -i {} +

check_style:
	@find . -name "*.[ch]" -exec clang-format -n {} +
