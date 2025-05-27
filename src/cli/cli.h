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
void show_error(const char *message);
int option_select(const char *prompt, int count_opt, const char **options);
int get_file_path(char path_file[], char mode);

void handle_load_graph(Graph **graph);
void handle_bfs_dfs(Graph *graph, int mode);
void handle_shortest_path();  // – Поиск кратчайшего пути между двумя вершинами
void handle_all_pairs_shortest_path();  // – Алгоритм ФлойдаУоршалла
void handle_mst();  // – Поиск минимального остовного дерева
void handle_tsp();  // – Решение задачи коммивояжёра
void handle_tsp_compare();  // – Сравнение алгоритмов TSP
void handle_export_to_dot(const Graph *graph);

#endif