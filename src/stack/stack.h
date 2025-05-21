#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// Узел стека
typedef struct StackNode {
  int value;
  struct StackNode* next;
} StackNode;

// Стек
typedef struct Stack {
  StackNode* top;
} Stack;

// Создание пустого стека
Stack* stack();

// Добавление элемента в стек
void push(Stack* stack, int value);

// Получение и удаление верхнего элемента стека
int pop(Stack* stack);

// Получение верхнего элемента без удаления
int top(const Stack* stack);

// Проверка, пуст ли стек
bool empty(const Stack* stack);

// Очистка и удаление стека
void destroy(Stack* stack);

#endif  // STACK_H
