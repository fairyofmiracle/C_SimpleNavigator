#include "../stack/stack.h"
#include "graph_algorithms.h"

int* depth_first_search(Graph* graph, int start_vertex) {
  if (!graph) return NULL;

  int size_graph = get_size_graph(graph);

  if (start_vertex < 0 || start_vertex >= size_graph) return NULL;

  int* visited = calloc(size_graph, sizeof(int));
  int* result = calloc(size_graph, sizeof(int));
  if (!visited || !result) {
    free(visited);
    free(result);
    return NULL;
  }

  Stack* s = stack();
  push(s, start_vertex);
  int index = 0;

  const int** matrix = get_matrix_graph(graph);

  while (!empty(s)) {
    int v = pop(s);

    if (!visited[v]) {
      visited[v] = 1;
      result[index++] = v;

      // Добавляем соседей в стек в обратном порядке
      for (int i = size_graph - 1; i >= 0; i--) {
        if (matrix[v][i] > 0 && !visited[i]) {
          push(s, i);
        }
      }
    }
  }

  destroy(s);
  free(visited);

  return result;  // result содержит size_graph элементов
}
