#ifndef _GRAPH_ALGORITHMS_H
#define _GRAPH_ALGORITHMS_H

#include "../graph/graph.h"

#define INF 2147483647

int* depth_first_search(Graph* graph, int start_vertex);

int* breadth_first_search(Graph* graph, int start_vertex);

int get_shortest_path_between_vertices(Graph* graph, int vertex1, int vertex2);
// int get_shortest_paths_between_all_vertices(Graph *graph, int
// **result);

// int get_least_spanning_tree(Graph *graph, int **result);

// tsm_result solve_traveling_salesman_problem(Graph *graph);
// tsm_result kamen_brute_force(Graph *graph);
// tsm_result kamen_close_points(Graph *graph);

#endif  // _GRAPH_ALGORITHMS_H