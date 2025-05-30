#include "../graph/graph.h"
#include "graph_algorithms.h"

TSM_RESULT *solve_tsp_held_karp(Graph *graph) {
  if (!graph || !graph->matrix || !graph->size) return NULL;
  if (is_digraph(graph)) return NULL;

  TSM_RESULT *res = create_tsm_result(graph->size);
  if (!res) return NULL;

  // Общее количество подмножеств городов (2^n)
  const int size = graph->size;
  const int totalSubsets = 1 << size;
  return res;
}