#ifndef SHORTEST_H
#define SHORTEST_H

#include "map.h"
#include "path.h"

#define COST_LIMIT 18        // the route cost the bonus asks to stay within
#define WIDE_EDGE_COST 1     // added when an edge spans 2 columns
#define MYSTERY_TO_MYSTERY 1 // not in the weight table, so assume the lowest

// weight of the edge between two nodes, -1 if there is no edge
int edgeWeight(const Map *map, int from, int to);

// dijkstra from every first row node, stores the cheapest route that reaches
// the last row and returns its cost
int shortestRoute(const Map *map, Path *route);

void printWeightedList(const Map *map);

#endif
