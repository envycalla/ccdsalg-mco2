#include "map.h"
#include "search.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// one search is too fast for clock(), so each one is repeated and averaged
#define TIMING_RUNS 2000

// returns the average time of one search in microseconds
static double timeSearch(const Map *map, Goal goal,
                         SearchResult (*search)(const Map *, Goal),
                         SearchResult *result) {
  clock_t start, end;
  int i;

  start = clock();
  for (i = 0; i < TIMING_RUNS; i++) {
    *result = search(map, goal);
  }
  end = clock();

  return (double)(end - start) * 1000000.0 / CLOCKS_PER_SEC / TIMING_RUNS;
}

static void runSearches(const Map *map, const char *title,
                        SearchResult (*search)(const Map *, Goal),
                        double times[]) {
  SearchResult result;
  int goal;

  printf("\n===== %s =====\n", title);
  for (goal = 0; goal < GOAL_COUNT; goal++) {
    times[goal] = timeSearch(map, (Goal)goal, search, &result);
    printf("%s: %d %s, %ld routes checked, %.3f us\n",
           goalName((Goal)goal), result.score,
           typeName(countedType((Goal)goal)), result.checked, times[goal]);
    printf("  ");
    printPath(map, &result.path);
  }
}

int main(void) {
  Map map;
  double dfsTimes[GOAL_COUNT], bfsTimes[GOAL_COUNT];
  unsigned seed = 0;
  int goal;

  printf("Enter seed (0 for a random map): ");
  if (scanf("%u", &seed) != 1) {
    seed = 0;
  }
  if (seed == 0) {
    seed = (unsigned)time(NULL);
  }
  srand(seed);
  generateMap(&map);

  printf("\nSeed: %u\n\n", seed);
  printf("===== Node Table =====\n");
  printNodeTable(&map);
  printf("\n===== Adjacency List =====\n");
  printAdjacencyList(&map);
  printf("\n===== Adjacency Matrix =====\n");
  printAdjacencyMatrix(&map);

  runSearches(&map, "Depth-First Search", depthFirstSearch, dfsTimes);
  runSearches(&map, "Breadth-First Search", breadthFirstSearch, bfsTimes);

  printf("\n===== Runtime Comparison (average of %d runs) =====\n",
         TIMING_RUNS);
  printf("%-16s %12s %12s\n", "Route", "DFS (us)", "BFS (us)");
  for (goal = 0; goal < GOAL_COUNT; goal++) {
    printf("%-16s %12.3f %12.3f\n", goalName((Goal)goal), dfsTimes[goal],
           bfsTimes[goal]);
  }

  return 0;
}
