#include "test.h"

#define NAME_F "lib_test/test_graph.txt"

#define SIZE_5 5
#define STR_GRAPH_5 \
  "5\n0 5 6 14 15\n5 0 7 10 6\n6 7 0 8 7\n14 10 8 0 9\n15 6 7 9 0\n"
#define RES_DIST_5 34
#define RES_DIST_APPROX (int)(RES_DIST_5 * 1.2)
#define RES_VERT_5 {0, 2, 3, 4, 1, 0}

// Граф для которого нет гамильтонова цикла.
#define STR_GRAPH_4 "4\n0 2 0 0\n2 0 3 1\n0 3 0 0\n0 1 0 0\n"

// Проверка корректной работы алгоритма.
START_TEST(test_normal_work_size_5) {
  FILE* f = fopen(NAME_F, "w");
  fprintf(f, STR_GRAPH_5);
  fclose(f);

  Graph* graph = load_graph_from_file(NAME_F);
  TSM_RESULT* res = solve_traveling_salesman_problem(graph);
  ck_assert_ptr_nonnull(res);
  ck_assert_ptr_nonnull(res->vertices);
  // Найденный путь не превышает оптимальный более чем на 20%.
  ck_assert_int_lt((int)res->distance, RES_DIST_APPROX);
  ck_assert_int_ge((int)res->distance, RES_DIST_5);

  // Проверяем что все вершины посещены.
  int set[SIZE_5] = {0};
  int vertex_sum = 0;
  for (int i = 0; i < SIZE_5 + 1; i++) set[res->vertices[i]] = 1;
  for (int i = 0; i < SIZE_5; i++) vertex_sum += set[i];
  ck_assert_int_eq(vertex_sum, SIZE_5);

  printf("%d\n", (int)res->distance);
  for (int i = 0; i < SIZE_5 + 1; i++) printf("%d-", res->vertices[i]);
  printf("\n");

  free_tsm_result(res);
  free_graph(graph);
}
END_TEST

// Путь не может быть найден.
START_TEST(test_not_find_path) {
  FILE* f = fopen(NAME_F, "w");
  fprintf(f, STR_GRAPH_4);
  fclose(f);

  Graph* graph = load_graph_from_file(NAME_F);
  TSM_RESULT* res = solve_traveling_salesman_problem(graph);
  ck_assert_ptr_null(res);

  free_tsm_result(res);
  free_graph(graph);
}
END_TEST

Suite* test_solve_traveling_salesman_problem(void) {
  Suite* s = suite_create("\033[1;35mTsp_ant_coluny\033[0m");
  TCase* tc = tcase_create("TSP_ant_colony");

  tcase_add_test(tc, test_normal_work_size_5);
  tcase_add_test(tc, test_not_find_path);
  suite_add_tcase(s, tc);
  return s;
}