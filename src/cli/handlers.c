#include <unistd.h>

#include "cli.h"

extern int usleep(size_t);

void draw_box(int y1, int x1, int y2, int x2) {
  mvaddch(y1, x1, ACS_ULCORNER);
  mvaddch(y1, x2, ACS_URCORNER);
  mvaddch(y2, x1, ACS_LLCORNER);
  mvaddch(y2, x2, ACS_LRCORNER);
  for (int x = x1 + 1; x < x2; x++) {
    mvaddch(y1, x, ACS_HLINE);
    mvaddch(y2, x, ACS_HLINE);
  }
  for (int y = y1 + 1; y < y2; y++) {
    mvaddch(y, x1, ACS_VLINE);
    mvaddch(y, x2, ACS_VLINE);
  }
}

int handle_bfs_dfs(Graph* graph, int mode) {
  // Инициализация цветов
  init_pair(1, COLOR_CYAN, COLOR_BLACK);    // Заголовок
  init_pair(2, COLOR_YELLOW, COLOR_BLACK);  // Текущая вершина
  init_pair(3, COLOR_GREEN, COLOR_BLACK);   // Посещённые вершины

  // Пример данных BFS (можно заменить реальным алгоритмом)
  int count = get_size_graph(graph);
  int* bfs_order = NULL;

  if (mode == MODE_DFS) {
    bfs_order = depth_first_search(graph, 0);
  } else
    bfs_order = breadth_first_search(graph, 0);

  int rows, cols;
  getmaxyx(stdscr, rows, cols);

  // Выводим заголовок
  attron(COLOR_PAIR(1) | A_BOLD);
  const char* title = "Результат BFS обхода графа";
  mvprintw(2, (cols - strlen(title)) / 2, "%s", title);
  attroff(COLOR_PAIR(1) | A_BOLD);

  // Рисуем рамку
  draw_box(4, cols / 2 - 15, 8, cols / 2 + 15);

  // Анимированный вывод вершин
  for (int i = 0; i < count; i++) {
    // Выводим уже посещённые вершины
    attron(COLOR_PAIR(3));
    for (int j = 0; j < i; j++) {
      mvprintw(6, cols / 2 - 10 + j * 3, "%d", bfs_order[j]);
      if (j < i - 1) {
        addch(ACS_RARROW);
        addch(' ');
      }
    }
    attroff(COLOR_PAIR(3));

    // Выделяем текущую вершину
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(6, cols / 2 - 10 + i * 3, "%d", bfs_order[i]);
    attroff(COLOR_PAIR(2) | A_BOLD);

    refresh();
    usleep(500000);  // Задержка 0.5 сек для анимации
  }

  // Подпись внизу
  attron(A_DIM);
  mvprintw(rows - 2, (cols - 20) / 2, "Нажмите любую клавишу...");
  attroff(A_DIM);

  getch();
  return 1;
}