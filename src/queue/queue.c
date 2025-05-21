#include "queue.h"


#include <stdio.h>
#include <stdlib.h>

// Создание пустой очереди
Queue* queue() {
  Queue* queue = (Queue*)malloc(sizeof(Queue));
  if (!queue) {
    fprintf(stderr, "Ошибка: не удалось выделить память под очередь\n");
    exit(EXIT_FAILURE);
  }
  queue->front = NULL;
  queue->back = NULL;
  return queue;
}

// Добавление элемента в очередь
void push(Queue* queue, int value) {
  QueueNode* node = (QueueNode*)malloc(sizeof(QueueNode));
  if (!node) {
    fprintf(stderr, "Ошибка: не удалось выделить память под элемент очереди\n");
    exit(EXIT_FAILURE);
  }
  node->value = value;
  node->next = NULL;

  if (queue->back) {
    queue->back->next = node;
  } else {
    queue->front = node;
  }
  queue->back = node;
}

// Удаление и возвращение первого элемента очереди
int pop(Queue* queue) {
  if (empty(queue)) {
    fprintf(stderr, "Ошибка: попытка удалить элемент из пустой очереди\n");
    exit(EXIT_FAILURE);
  }

  QueueNode* node = queue->front;
  int value = node->value;
  queue->front = node->next;
  if (queue->front == NULL) {
    queue->back = NULL;
  }
  free(node);
  return value;
}

// Получение первого элемента без удаления
int front(const Queue* queue) {
  if (empty(queue)) {
    fprintf(stderr, "Ошибка: попытка получить элемент из пустой очереди\n");
    exit(EXIT_FAILURE);
  }
  return queue->front->value;
}

// Получение последнего элемента без удаления
int back(const Queue* queue) {
  if (empty(queue)) {
    fprintf(stderr,
            "Ошибка: попытка получить последний элемент из пустой очереди\n");
    exit(EXIT_FAILURE);
  }
  return queue->back->value;
}

// Проверка, пуста ли очередь
bool empty(const Queue* queue) { return queue->front == NULL; }

// Очистка и удаление очереди
void destroy(Queue* queue) {
  while (!empty(queue)) {
    pop(queue);
  }
  free(queue);
}
