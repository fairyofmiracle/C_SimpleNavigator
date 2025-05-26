#include "test.h"

#define NAME_DFS_FILE "lib_test/dfs_graph.txt"
#define STR_DFS_GRAPH "4\n0 1 0 1\n1 0 1 1\n0 1 0 1\n1 1 1 0\n"
#define EXPECTED_DFS_ORDER \
  { 0, 1, 2, 3 }

START_TEST(test_depth_first_search_basic) {
  FILE* f = fopen(NAME_DFS_FILE, "w");
  fprintf(f, STR_DFS_GRAPH);
  fclose(f);

  Graph* graph = load_graph_from_file(NAME_DFS_FILE);
  ck_assert_ptr_nonnull(graph);

  int* dfs_result = depth_first_search(graph, 0);
  ck_assert_ptr_nonnull(dfs_result);

  int expected[] = EXPECTED_DFS_ORDER;
  for (int i = 0; i < graph->size; ++i) {
    ck_assert_int_eq(dfs_result[i], expected[i]);
  }

  free(dfs_result);
  free_graph(graph);
}
END_TEST

Suite* test_depth_first_search(void) {
  Suite* s = suite_create("\033[35mdepth_first_search_basic\033[0m");
  TCase* tc = tcase_create("depth_first_search_basic");

  tcase_add_test(tc, test_depth_first_search_basic);

  suite_add_tcase(s, tc);
  return s;
}
