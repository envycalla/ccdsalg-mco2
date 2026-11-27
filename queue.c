#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

int createQueue(Queue *q) {
  int status = 1;

  q->items = (Path *)malloc(sizeof(Path) * QUEUE_START);
  q->head = 0;
  q->count = 0;
  q->capacity = QUEUE_START;
  if (q->items == NULL) {
    printf("Error: not enough memory for the queue.\n");
    q->capacity = 0;
    status = 0;
  }

  return status;
}

void destroyQueue(Queue *q) {
  free(q->items);
  q->items = NULL;
  q->head = 0;
  q->count = 0;
  q->capacity = 0;
}

int enqueue(Queue *q, Path elem) {
  Path *bigger;
  int i;
  int status = 1;

  if (q->count == q->capacity) {
    bigger = (Path *)realloc(q->items, sizeof(Path) * q->capacity * 2);
    if (bigger == NULL) {
      printf("Error: not enough memory to grow the queue.\n");
      status = 0;
    } else {
      // the elements that wrapped around to the start have to move right
      // after the old end, or the order breaks
      for (i = 0; i < q->head; i++) {
        bigger[q->capacity + i] = bigger[i];
      }
      q->items = bigger;
      q->capacity *= 2;
    }
  }

  if (status == 1) {
    q->items[(q->head + q->count) % q->capacity] = elem;
    q->count++;
  }

  return status;
}

Path dequeue(Queue *q) {
  Path elem;

  elem.length = 0;
  if (isQueueEmpty(q) == 0) {
    elem = q->items[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->count--;
  }

  return elem;
}

int isQueueEmpty(Queue *q) { return q->count == 0; }
