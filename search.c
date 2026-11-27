#include "search.h"
#include "queue.h"
#include "stack.h"
#include <stdio.h>

const char *goalName(Goal goal) {
  const char *names[] = {"Most treasure", "Most mystery", "Safest",
                         "Most dangerous"};
  return names[goal];
}

// the node type each goal counts along a route
static NodeType countedType(Goal goal) {
  NodeType types[] = {TREASURE, MYSTERY, ENEMY, ENEMY};
  return types[goal];
}

static int scorePath(const Map *map, const Path *path, Goal goal) {
  int i;
  int score = 0;

  for (i = 0; i < path->length; i++) {
    if (map->nodes[path->nodes[i]].type == countedType(goal)) {
      score++;
    }
  }

  return score;
}

// the safest route wants the fewest enemies, every other goal wants the most
static int isBetter(int score, int best, Goal goal) {
  return goal == SAFEST ? score < best : score > best;
}

// compares a finished route with the best one so far
static void checkRoute(const Map *map, const Path *path, Goal goal,
                       SearchResult *result) {
  int score = scorePath(map, path, goal);

  if (result->checked == 0 || isBetter(score, result->score, goal)) {
    result->path = *path;
    result->score = score;
  }
  result->checked++;
}

static int isLastRow(const Map *map, int id) {
  return map->nodes[id].row == ROWS - 1;
}

SearchResult depthFirstSearch(const Map *map, Goal goal) {
  SearchResult result;
  Stack stack;
  Path current, next;
  int i, last;

  result.path.length = 0;
  result.score = 0;
  result.checked = 0;

  if (createStack(&stack) == 1) {
    // pushed right to left so the leftmost start is explored first
    for (i = map->nodeCount - 1; i >= 0; i--) {
      if (map->nodes[i].row == 0) {
        current.nodes[0] = i;
        current.length = 1;
        push(&stack, current);
      }
    }

    while (isEmpty(&stack) == 0) {
      current = pop(&stack);
      last = current.nodes[current.length - 1];
      if (isLastRow(map, last)) {
        checkRoute(map, &current, goal, &result);
      } else {
        for (i = map->listSize[last] - 1; i >= 0; i--) {
          next = current;
          next.nodes[next.length] = map->list[last][i];
          next.length++;
          push(&stack, next);
        }
      }
    }

    destroyStack(&stack);
  }

  return result;
}

SearchResult breadthFirstSearch(const Map *map, Goal goal) {
  SearchResult result;
  Queue queue;
  Path current, next;
  int i, last;

  result.path.length = 0;
  result.score = 0;
  result.checked = 0;

  if (createQueue(&queue) == 1) {
    for (i = 0; i < map->nodeCount; i++) {
      if (map->nodes[i].row == 0) {
        current.nodes[0] = i;
        current.length = 1;
        enqueue(&queue, current);
      }
    }

    // every route has one node per row, so routes leave the queue one row at
    // a time and all of them reach the last row together
    while (isQueueEmpty(&queue) == 0) {
      current = dequeue(&queue);
      last = current.nodes[current.length - 1];
      if (isLastRow(map, last)) {
        checkRoute(map, &current, goal, &result);
      } else {
        for (i = 0; i < map->listSize[last]; i++) {
          next = current;
          next.nodes[next.length] = map->list[last][i];
          next.length++;
          enqueue(&queue, next);
        }
      }
    }

    destroyQueue(&queue);
  }

  return result;
}

void printPath(const Map *map, const Path *path) {
  int i;
  const Node *node;

  for (i = 0; i < path->length; i++) {
    node = &map->nodes[path->nodes[i]];
    printf("%s%c%d", i > 0 ? " -> " : "", typeSymbol(node->type),
           path->nodes[i]);
  }
  printf("\n");
}
