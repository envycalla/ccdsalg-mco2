#ifndef SEARCH_H
#define SEARCH_H

#include "map.h"
#include "path.h"

typedef enum { MOST_TREASURE, MOST_MYSTERY, SAFEST, MOST_DANGEROUS } Goal;

#define GOAL_COUNT 4

typedef struct {
  Path path;
  int score;    // number of the counted node type on the path
  long checked; // number of complete routes that were compared
} SearchResult;

const char *goalName(Goal goal);

// the node type each goal counts along a route
NodeType countedType(Goal goal);

SearchResult depthFirstSearch(const Map *map, Goal goal);
SearchResult breadthFirstSearch(const Map *map, Goal goal);

void printPath(const Map *map, const Path *path);

#endif
