#include "map.h"
#include "search.h"
#include "shortest.h"
#include <limits.h>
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
    printf("%s: %d %s, %ld routes checked, %.3f us\n", goalName((Goal)goal),
           result.score, typeName(countedType((Goal)goal)), result.checked,
           times[goal]);
    printf("  ");
    printPath(map, &result.path);
  }
}

// reads a whole line so input like -5 or 12abc is rejected instead of
// being quietly turned into some other seed
static int readSeed(unsigned *seed) {
  char line[64];
  char *end;
  unsigned long value;
  int status = 0;

  if (fgets(line, sizeof(line), stdin) != NULL && line[0] >= '0' &&
      line[0] <= '9') {
    value = strtoul(line, &end, 10);
    if ((*end == '\n' || *end == '\r' || *end == '\0') && value <= UINT_MAX) {
      *seed = (unsigned)value;
      status = 1;
    }
  }

  return status;
}

int main(void) {
  static Map map;
  double dfsTimes[GOAL_COUNT], bfsTimes[GOAL_COUNT];
  unsigned seed = 0;
  Path route;
  int goal, cost;
  int status = 0;

  printf("Enter seed (0 for a random map): ");
  if (readSeed(&seed) == 0) {
    printf("Error: the seed must be a whole number from 0 to %u.\n", UINT_MAX);
    status = 1;
  }

  if (status == 0) {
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

    printf("\n===== Bonus: Weighted Edges =====\n");
    printf("Each child is shown as id(weight).\n");
    printWeightedList(&map);
    cost = shortestRoute(&map, &route);
    printf("\nShortest route (cost %d, %s the limit of %d):\n  ", cost,
           cost <= COST_LIMIT ? "within" : "over", COST_LIMIT);
    printPath(&map, &route);
  }

  return status;
}
