#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

int createStack(Stack *s) {
  int status = 1;

  s->items = (Path *)malloc(sizeof(Path) * STACK_START);
  s->top = -1;
  s->capacity = STACK_START;
  if (s->items == NULL) {
    printf("Error: not enough memory for the stack.\n");
    s->capacity = 0;
    status = 0;
  }

  return status;
}

void destroyStack(Stack *s) {
  free(s->items);
  s->items = NULL;
  s->top = -1;
  s->capacity = 0;
}

int push(Stack *s, Path elem) {
  Path *bigger;
  int status = 1;

  if (s->top == s->capacity - 1) {
    bigger = (Path *)realloc(s->items, sizeof(Path) * s->capacity * 2);
    if (bigger == NULL) {
      printf("Error: not enough memory to grow the stack.\n");
      status = 0;
    } else {
      s->items = bigger;
      s->capacity *= 2;
    }
  }

  if (status == 1) {
    s->top++;
    s->items[s->top] = elem;
  }

  return status;
}

Path pop(Stack *s) {
  Path elem;

  elem.length = 0;
  if (isEmpty(s) == 0) {
    elem = s->items[s->top];
    s->top--;
  }

  return elem;
}

int isEmpty(Stack *s) { return s->top == -1; }
