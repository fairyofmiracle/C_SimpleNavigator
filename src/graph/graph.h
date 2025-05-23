#ifndef GRAPH_H
#define GRAPH_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WRONG_F "Error: incorrect input data format\n"
#define INCORRECT_PARAM "Error: incorrect parameters\n"

/** Структура для графа в виде матрицы смежности.
 *
 * @param size Количество вершин.
 * @param matrix Матрица смежности.
 */
typedef struct {
  int size;
  int **matrix;
} Graph;

/** Чтения графа в виде матрицы смежности из файла.
 *
 * @param filename Путь к файлу.
 * @param graph Указатель на граф.
 * @return При успешном чтении 0, иначе 1.
 * @note При успешном создании графа после завершении работы с ним следует
 * освободить память функцией free_graph().
 */
int load_graph_from_file(const char *filename, Graph *graph);

/** Запись графа в файл в формате dot.
 *
 * @param filename Путь к файлу.
 * @param graph Указатель на граф.
 * @return При успешной записи 0, иначе 1.
 */
int export_graph_to_dot(const char *filename, const Graph *graph);

/** Выделение памяти для матрицы смежности и установка размера графа.
 *
 * @param size Количество вершин графа, размер.
 * @param graph Указатель на граф.
 * @return При успешном выделении памяти 0, иначе 1.
 * @note При успешном создании графа после завершении работы с ним следует
 * освободить память функцией free_graph().
 */
int create_graph(int size, Graph *graph);

/** Освобождение выделеной памяти для матрицы смежности и установка размера
 * графа в 0
 *
 * @param graph Указатель на граф.
 */
void free_graph(Graph *graph);

#endif