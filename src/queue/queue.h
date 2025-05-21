#ifndef QUEUE_H
#define QUEUE_H

// #include <stdbool.h>

#include <stdio.h>
#include <stdlib.h>

// Узел очереди
typedef struct QueueNode {
  int value;
  struct QueueNode* next;
} QueueNode;

// Очередь
typedef struct Queue {
  QueueNode* front;
  QueueNode* back;
} Queue;

// Создание пустой очереди
Queue* queue();

// Добавление элемента в очередь
void push(Queue* queue, int value);

// Получение и удаление первого элемента очереди
int pop(Queue* queue);

// Получение первого элемента без удаления
int front(const Queue* queue);

// Получение последнего элемента без удаления
int back(const Queue* queue);

// Проверка, пуста ли очередь
bool empty(const Queue* queue);

// Очистка и удаление очереди
void destroy(Queue* queue);

#endif  // QUEUE_H
