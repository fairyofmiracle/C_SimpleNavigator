#ifndef CLI_H
#define CLI_H

#include <dirent.h>
#include <ncurses.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>

#include "../algorithm/graph_algorithms.h"

#define ESCAPE 27
#define ENTER 10
#define SPACE 32
#define TARGET -4 /* Код для выбранной клетки.  */

#define MAX_FILES 100 /* Колличество файлов.  */
#define MIN_TIME 100  /* Минимальное время задержки.  */

#define MODE_BFS 2 /* Поиск BFS.  */
#define MODE_DFS 2 /* Поиск DFS.  */

#define MODE_F 0 /* Файл.  */
#define MODE_D 1 /* Директория.  */

extern int nanosleep(const struct timespec *__requested_time,
                     struct timespec *__remaining);

void menu_initializer();
int key_prompt(const char *prompt);
int option_select(const char *prompt, int count_opt, const char **options);
int handle_load_graph(Graph **graph);
int get_file_path(char path_file[], char mode);

int handle_bfs_dfs(Graph *graph, int mode);
int handle_shortest_path();  // – Поиск кратчайшего пути между двумя вершинами
int handle_all_pairs_shortest_path();  // – Алгоритм ФлойдаУоршалла
int handle_mst();                      // – Поиск минимального остовного дерева
int handle_tsp();                      // – Решение задачи коммивояжёра
int handle_tsp_compare();              // – Сравнение алгоритмов TSP
int handle_export_to_dot();            // – Экспорт в DOT - формат

#endif