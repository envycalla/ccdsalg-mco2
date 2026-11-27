#include "map.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static void runSearches(const Map *map, const char *title,
                        SearchResult (*search)(const Map *, Goal)) {
  SearchResult result;
  int goal;

  printf("\n===== %s =====\n", title);
  for (goal = 0; goal < GOAL_COUNT; goal++) {
    result = search(map, (Goal)goal);
    printf("%s (%d): ", goalName((Goal)goal), result.score);
    printPath(map, &result.path);
  }
}

int main(void) {
  Map map;
  unsigned seed;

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

  runSearches(&map, "Depth-First Search", depthFirstSearch);
  runSearches(&map, "Breadth-First Search", breadthFirstSearch);

  return 0;
}
