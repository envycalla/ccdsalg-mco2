#include "map.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  Map map;
  SearchResult result;
  unsigned seed;
  int goal;

  seed = (unsigned)time(NULL);
  srand(seed);
  generateMap(&map);

  printf("Seed: %u\n\n", seed);
  printf("===== Node Table =====\n");
  printNodeTable(&map);
  printf("\n===== Adjacency List =====\n");
  printAdjacencyList(&map);
  printf("\n===== Adjacency Matrix =====\n");
  printAdjacencyMatrix(&map);

  printf("\n===== Depth-First Search =====\n");
  for (goal = 0; goal < GOAL_COUNT; goal++) {
    result = depthFirstSearch(&map, (Goal)goal);
    printf("%s (%d): ", goalName((Goal)goal), result.score);
    printPath(&map, &result.path);
  }

  return 0;
}
