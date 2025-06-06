/**
 * @file tsp_held_karp.c
 * @brief Реализация алгоритма Хелда-Карпа для решения задачи коммивояжера
 *
 * @details
 * Алгоритм Хелда-Карпа - это динамический алгоритм для точного решения задачи
 * коммивояжера. Особенности данной реализации:
 * - Работает с симметричными, неориентированными графами
 * - Использует динамическое программирование для нахождения оптимального
 * маршрута
 * - Временная сложность O(n^2 * 2^n)
 * - Пространственная сложность O(n * 2^n)
 *
 * @note Для больших графов (n > 20) рекомендуется использовать эвристические
 * методы, так как алгоритм требует значительных вычислительных ресурсов.
 */

#include "../graph/graph.h"
#include "graph_algorithms.h"
#include "utils.h"

static int get_result(int size, int **path, int graph_matrix[size][size],
                      int **dp, TSM_RESULT *res);
static void fill_dp(int size, int **path, int graph_matrix[size][size],
                    int **dp);

/**
 * @brief Решает задачу коммивояжера (TSP) с помощью алгоритма
 * Хелда-Карпа (Оптимальное решение).
 *
 * @param graph Указатель на граф.
 * @return TSM_RESULT* если путь не найден NULL. Память для TSM_RESULT*
 * выделяется динамически, следует вызвать free_tsm_result() для освобождения
 * выделенной памяти при завершении работы с TSM_RESULT*.
 * @note Данная реализация применима для семеричного, неориентированного графа.
 */
TSM_RESULT *solve_tsp_held_karp(const Graph *graph) {
  if (!graph || !graph->matrix || !graph->size) return NULL;

  const int size = get_size_graph(graph);

  TSM_RESULT *res = create_tsm_result(size);
  if (!res) return NULL;

  // Общее количество подмножеств городов (2^n)
  const int totalSubsets = 1 << size;
  const int **matrix = get_matrix_graph(graph);
  int graph_matrix[size][size];
  matrix_zero_to_default(size, graph_matrix, matrix);

  // Используем динамическое выделение памяти для больших массивов
  int **dp = create_matrix(totalSubsets, size);
  int **path = create_matrix(totalSubsets, size);
  if (!dp || !path) {
    remove_matrix(dp, totalSubsets);
    remove_matrix(path, totalSubsets);
    errno = ENOMEM;
    return NULL;
  }

  // Заполняем массивы дефолтными значеничми.
  for (int i = 0; i < totalSubsets; i++) {
    for (int j = 0; j < size; j++) {
      dp[i][j] = INF;
      path[i][j] = -1;
    }
  }

  fill_dp(size, path, graph_matrix, dp);

  // Проверка на наличие решения
  if (get_result(size, path, graph_matrix, dp, res)) {
    fprintf(stderr, "Error: it is impossible to set a route (INF)\n");
    free_tsm_result(res);
    res = NULL;
  }

  // Освобождаем память
  remove_matrix(dp, totalSubsets);
  remove_matrix(path, totalSubsets);

  return res;
}

/**
 * @brief Копирует матрицы с заменой нулевых значений на INF.
 *
 * @param size Количество вершин графа.
 * @param dest Матрица куда переносятся данные.
 * @param src Матрица источник данных.
 */
void matrix_zero_to_default(int size, int dest[size][size], const int **src) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      dest[i][j] = src[i][j] == 0 ? INF : src[i][j];
    }
  }
}

/**
 * @brief Заплняет таблицу динамического программирования. Высчитывает
 * минимальную стоимость пути для каждого подмножества вершин. А также заполняет
 * таблицу порядка подмножества вершин.
 *
 * @param size Количество вершин графа.
 * @param path Таблица с путями для кажой комбинации вершин.
 * @param graph_matrix Матрица смежности графа.
 * @param dp Таблица с подмножеством вершин и минимальное расстояние для них.
 */
static void fill_dp(int size, int **path, int graph_matrix[size][size],
                    int **dp) {
  const int totalSubsets = 1 << size;
  // Базовый случай: начало из города 0
  dp[1][0] = 0;  // Стоимость маршрута 0

  // Основной алгоритм: перебираем все возможные подмножества городов
  for (int mask = 1; mask < totalSubsets; mask++) {
    for (int u = 0; u < size; u++) {
      // Проверяем, что город u присутствует в текущем подмножестве иначе
      // пропустить итерацию.
      if (!(mask & (1 << u))) continue;

      // Перебираем все города, которые еще не посещены
      for (int v = 0; v < size; v++) {
        if (mask & (1 << v)) continue;  // Пропускаем уже посещенные

        // Обновляем стоимость для нового подмножества
        int newMask = mask | (1 << v);
        if (dp[mask][u] != INF && graph_matrix[u][v] != INF) {
          dp[newMask][v] =
              min(dp[newMask][v], dp[mask][u] + graph_matrix[u][v]);
          path[newMask][v] = u;  // Запоминаем, что в v пришли из u
        }
      }
    }
  }
}

/**
 * @brief Получает минимальный путь и список посещенных вершин, заносит данные в
 * TSM_RESULT*.
 *
 * @param size Количество вершин графа.
 * @param path Таблица с путями для кажой комбинации вершин.
 * @param graph_matrix Матрица смежности графа.
 * @param dp Таблица с подмножеством вершин и минимальное расстояние для них.
 * @param res Указатель на TSM_RESULT.
 * @return 0 в случае успеха, иначе -1.
 */
static int get_result(int size, int **path, int graph_matrix[size][size],
                      int **dp, TSM_RESULT *res) {
  // Находим минимальную стоимость и последний город
  int last_city = -1;
  int full_mask = (1 << size) - 1;
  int minCost = INF;

  for (int i = 1; i < size; i++) {
    if (dp[full_mask][i] != INF && graph_matrix[i][0] != 0) {
      int totalCost = dp[full_mask][i] + graph_matrix[i][0];
      if (totalCost < minCost) {
        minCost = totalCost;
        last_city = i;
      }
    }
  }

  // Проверка на наличие решения
  if (minCost == INF || last_city == -1) return -1;

  res->distance = minCost;

  // Восстанавливаем маршрут
  int current_mask = full_mask;
  int current_city = last_city;
  int route_length = size;

  // Заполняем маршрут с конца
  res->vertices[route_length--] = 0;  // Замыкаем цикл
  while (current_mask != 1) {
    res->vertices[route_length--] = current_city;
    int prev_city = path[current_mask][current_city];
    current_mask ^= (1 << current_city);
    current_city = prev_city;
  }
  res->vertices[0] = 0;  // Начинаем с города 0
  return 0;
}