#ifndef STACK_H
#define STACK_H

#include "path.h"

#define STACK_START 64 // starting capacity, doubles when full

typedef struct {
  Path *items;
  int top; // index of the top element
  int capacity;
} Stack;

int createStack(Stack *s); // returns 0 on failure
void destroyStack(Stack *s);
int push(Stack *s, Path elem); // returns 0 if it could not grow
Path pop(Stack *s);
int isEmpty(Stack *s);

#endif
