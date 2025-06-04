#ifndef _GRAPH_ALGORITHMS_H
#define _GRAPH_ALGORITHMS_H

#include <limits.h>
#include <stdbool.h>

#include "../graph/graph.h"

#define INF INT_MAX

/**
 * @brief Структура для представления пути TSP.
 *
 * @param vertices Mассив с искомым маршрутом (с порядком обхода вершин).
 * @param distance Длина этого маршрута.
 */
typedef struct tsm_result {
  int* vertices;
  double distance;
} TSM_RESULT;

int* depth_first_search(Graph* graph, int start_vertex);

int* breadth_first_search(Graph* graph, int start_vertex);

int get_shortest_path_between_vertices(Graph* graph, int vertex1, int vertex2);

int** get_shortest_paths_between_all_vertices(Graph* graph);

int** get_least_spanning_tree(Graph* graph);

// TSM_RESULT* solve_traveling_salesman_problem(Graph *graph);

TSM_RESULT* solve_tsp_nearest_neighbor(Graph* graph);

TSM_RESULT* solve_tsp_held_karp(Graph* graph);

TSM_RESULT* create_tsm_result(int size);
void free_tsm_result(TSM_RESULT* result);
int min(int a, int b);
void matrix_zero_to_default(int size, int dest[size][size], const int** src);
// int safe_add(int a, int b);

#endif  // _GRAPH_ALGORITHMS_H