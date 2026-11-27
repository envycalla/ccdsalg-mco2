#ifndef QUEUE_H
#define QUEUE_H

#include "path.h"

#define QUEUE_START 64 // starting capacity, doubles when full

// circular queue, head is the index of the front element
typedef struct {
  Path *items;
  int head;
  int count;
  int capacity;
} Queue;

int createQueue(Queue *q); // returns 0 on failure
void destroyQueue(Queue *q);
int enqueue(Queue *q, Path elem); // returns 0 if it could not grow
Path dequeue(Queue *q);
int isQueueEmpty(Queue *q);

#endif
