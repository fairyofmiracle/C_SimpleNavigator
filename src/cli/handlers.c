#include <unistd.h>

#include "cli.h"

extern int usleep(size_t);
static int get_start_vertex(int count, int mode);
static void print_order(int count, int order[], int mode);
static void file_prompt(char filepath[]);

/**
 * @brief Загрузить graph из файла.
 * @param graph Указатель на указатель графа.
 */
void handle_load_graph(Graph** graph) {
  char file_name[FILENAME_MAX] = {0};
  int status = get_file_path(file_name, MODE_F);
  if (!status) {
    if (*graph) free_graph(*graph);
    *graph = load_graph_from_file(file_name);
  }

  if (!*graph) {
    clear();
    refresh();
    show_error("Couldn't get the gpaph");
  }
}

/**
 * @brief Поиск bfs или dfs.
 * @param graph Указатель на граф.
 * @param mode Определяет используемый алгоритм MODE_BFS или MODE_DFS.
 */
void handle_bfs_dfs(Graph* graph, int mode) {
  int count = get_size_graph(graph);
  if (count == 0) {
    show_error("Graph is empty!");
    return;
  }

  int start_vertex = get_start_vertex(count, mode);
  if (start_vertex == ESCAPE) return;

  int* order = (mode == MODE_DFS) ? depth_first_search(graph, start_vertex)
                                  : breadth_first_search(graph, start_vertex);

  if (!order) {
    show_error(
        "Algorithm execution failed - graph may be too large or invalid");
    return;
  }

  print_order(count, order, mode);

  free(order);
}

/**
 * @brief Вывести список посещенных вершин в двух вариантах: числовом и
 * буквенном.
 * @param count Количество вершин графа.
 * @param order Список почещенных вершин.
 * @param mode Определяет используемый алгоритм MODE_BFS или MODE_DFS.
 */
static void print_order(int count, int order[], int mode) {
  char name1[NAME_SIZE + 1] = {0};
  clear();
  const char* result_title =
      (mode == MODE_DFS) ? "DFS Traversal Result" : "BFS Traversal Result";

  attron(COLOR_PAIR(1) | A_BOLD);
  mvprintw(2, (COLS - strlen(result_title)) / 2, "%s", result_title);
  attroff(COLOR_PAIR(1) | A_BOLD);

  attron(COLOR_PAIR(2) | A_BOLD);
  for (int i = 0; i < count; i++) {
    mvprintw(6, 5 + i * 4, "%d", order[i]);
    if (i < count - 1) printw(" > ");
    // Буквенное представление.
    get_name_vertex(name1, i);
    mvprintw(8, 5 + i * 4, "%s", name1);
    if (i < count - 1) printw(" > ");

    refresh();
    usleep(300000);
  }
  attroff(COLOR_PAIR(2) | A_BOLD);
  mvprintw(LINES - 2, (COLS - 20) / 2, "Press any key to continue...");
  getch();
}

/**
 * @brief Указать номер вершины графа.
 * @param count Количество вершин графа.
 * @param mode Определяет используемый алгоритм MODE_BFS или MODE_DFS.
 */
static int get_start_vertex(int count, int mode) {
  int start_vertex = -1;
  while (1) {
    clear();

    // Вывод заголовка
    const char* title = (mode == MODE_DFS)
                            ? "DFS Traversal - Select start vertex"
                            : "BFS Traversal - Select start vertex";
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(2, (COLS - strlen(title)) / 2, "%s", title);
    attroff(COLOR_PAIR(1) | A_BOLD);

    mvprintw(4, 5, "Enter start vertex [0-%d] or ESC to cancel:", count - 1);

    int ch = getch();
    if (ch == ESCAPE) return ESCAPE;
    ungetch(ch);  // Вернуть символ обратно в stdin

    echo();
    scanw("%d", &start_vertex);
    noecho();

    // Если ввод коректен завершить цикл
    if (start_vertex >= 0 && start_vertex < count) {
      break;
    }

    // Ошибка ввода
    attron(COLOR_PAIR(3));
    mvprintw(6, 5, "Error: Vertex must be between 0 and %d!", count - 1);
    attroff(COLOR_PAIR(3));
    mvprintw(8, 5, "Press any key to try again...");
    refresh();
    getch();
  }
  return start_vertex;
}

/**
 * @brief Сохраняет граф в файл формата .dot.
 * @param graph Указатель на граф.
 */
void handle_export_to_dot(const Graph* graph) {
  char file_name[FILENAME_MAX] = {0};
  char file_path[FILENAME_MAX] = {0};
  file_prompt(file_name);
  /* Если в имени файла присутствует символ ESCAPE, операция отменяется.  */
  int status = strchr(file_name, ESCAPE) ? ESCAPE : 0;
  if (!status) status = get_file_path(file_path, MODE_D);
  if (strlen(file_path) + strlen(file_name) + 2 > FILENAME_MAX) status = ESCAPE;

  if (!status) {
    strcat(file_path, "/");
    strcat(file_path, file_name);
    status = export_graph_to_dot(file_path, graph);
  }
  clear();
  if (!status) {
    key_prompt("\nGraph has been saved to format .dot, Press any key");
  } else {
    show_error("The save failed.");
  }
}

/**
 * @brief Получить путь к файлу.
 * @param filepath строка для хранения пути к файлу.
 */
static void file_prompt(char filepath[]) {
  clear();
  refresh();
  printw("Enter the name of the file:");
  getnstr(filepath, FILENAME_MAX - 1);
}
