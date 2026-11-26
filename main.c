#include "map.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

  return 0;
}
