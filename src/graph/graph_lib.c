#include "graph.h"

static int is_digraph(const Graph *graph);
static void save_digraph_to_dot(FILE *f, const Graph *graph);
static void save_graph_to_dot(FILE *f, const Graph *graph);

int load_graph_from_file(const char *filename, Graph *graph) {
  if (filename == NULL || graph == NULL) {
    fprintf(stderr, INCORRECT_PARAM);
    return 1;
  }
  int status = 0;
  int size = 0;
  FILE *f = fopen(filename, "r");

  if (f == NULL) {
    perror(filename);
    return 1;
  }

  if (fscanf(f, "%d", &size) != 1 || size < 0) {
    fprintf(stderr, WRONG_F);
    fclose(f);
    return 1;
  }

  status = create_graph(size, graph);

  for (int i = 0; i < size && !status; i++) {
    for (int j = 0; j < size && !status; j++) {
      if (fscanf(f, "%d", &(graph->matrix[i][j])) != 1 ||
          graph->matrix[i][j] < 0) {
        fprintf(stderr, WRONG_F);
        free_graph(graph);
        status = 1;
      }
    }
  }

  fclose(f);
  return status;
}

#define MEM_FALSE()                 \
  {                                 \
    if (graph->matrix[i] == NULL) { \
      graph->size = i;              \
      free_graph(graph);            \
      errno = ENOMEM;               \
      status = 1;                   \
    }                               \
  }
int create_graph(int size, Graph *graph) {
  int status = 0;

  if (size < 1 || graph == NULL) {
    fprintf(stderr, INCORRECT_PARAM);
    return 1;
  }

  graph->size = size;
  graph->matrix = (int **)calloc(size, sizeof(int *));

  if (graph->matrix != NULL) {
    for (int i = 0; i < size && !status; i++) {
      graph->matrix[i] = (int *)calloc(size, sizeof(int));
      MEM_FALSE()
    }
  } else {
    errno = ENOMEM;
    status = 1;
  }

  return status;
}

void free_graph(Graph *graph) {
  if (graph == NULL) return;

  if (graph->matrix != NULL) {
    for (int i = 0; i < graph->size; i++) free(graph->matrix[i]);

    free(graph->matrix);
    graph->matrix = NULL;
  }

  graph->size = 0;
}

int export_graph_to_dot(const char *filename, const Graph *graph) {
  if (graph == NULL || filename == NULL) {
    fprintf(stderr, INCORRECT_PARAM);
    return 1;
  }
  int status = 0;
  FILE *f = fopen(filename, "w");

  if (f == NULL) {
    perror(filename);
    return 1;
  }

  if (is_digraph(graph)) {
    save_digraph_to_dot(f, graph);
  } else
    save_graph_to_dot(f, graph);

  fclose(f);
  return status;
}

/** Определение является ли граф ориентированным. Проверка на симетричность
 * матрицы сможности.
 *
 * @param graph Указатель на граф.
 * @return Если диграф 1, иначе 0.
 */
static int is_digraph(const Graph *graph) {
  int is_dig = 0;
  for (int i = 0; i < graph->size && !is_dig; i++) {
    for (int j = i + 1; j < graph->size && !is_dig; j++) {
      if (graph->matrix[i][j] != graph->matrix[j][i]) is_dig = 1;
    }
  }
  return is_dig;
}

/** Запись в файл граф.
 *
 * @param f Файл.
 * @param graph Указатель на граф.
 * @return При успешной записи 0, иначе 1.
 */
static void save_graph_to_dot(FILE *f, const Graph *graph) {
  fprintf(f, "graph graphname {\n");
  for (int i = 0; i < graph->size; i++) {
    for (int j = i; j < graph->size; j++) {
      if (graph->matrix[i][j] != 0) {
        fprintf(f, "\t%d -- %d [label=%d];\n", i, j, graph->matrix[i][j]);
      }
    }
  }
  fprintf(f, "}\n");
}

/** Запись в файл граф.
 *
 * @param f Файл.
 * @param graph Указатель на diграф.
 * @return При успешной записи 0, иначе 1.
 */
static void save_digraph_to_dot(FILE *f, const Graph *graph) {
  fprintf(f, "digraph graphname {\n");
  for (int i = 0; i < graph->size; i++) {
    for (int j = 0; j < graph->size; j++) {
      if (graph->matrix[i][j] != 0) {
        fprintf(f, "\t%d -> %d [label=%d];\n", i, j, graph->matrix[i][j]);
      }
    }
  }
  fprintf(f, "}\n");
}