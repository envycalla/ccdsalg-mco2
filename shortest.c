#include "shortest.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// weight from the type table in the specs
static int typeWeight(NodeType from, NodeType to) {
  int lowest = from == ENEMY || to == ENEMY ||
               (from == TREASURE && to == MYSTERY) ||
               (from == MYSTERY && to == TREASURE);
  int weight;

  // mystery to mystery is kept apart from the lowest case since its weight
  // is only assumed and may need to change
  if (lowest) { // NOLINT(bugprone-branch-clone)
    weight = 1;
  } else if (from == MYSTERY && to == MYSTERY) {
    weight = MYSTERY_TO_MYSTERY;
  } else if (from == MYSTERY) {
    weight = 3; // mystery to rest or merchant
  } else if (from == TREASURE || to == TREASURE || to == MYSTERY) {
    // treasure to rest or merchant, or rest or merchant to treasure or mystery
    weight = 2;
  } else {
    weight = 4; // rest to merchant or merchant to rest
  }

  return weight;
}

int edgeWeight(const Map *map, int from, int to) {
  const Node *a = &map->nodes[from];
  const Node *b = &map->nodes[to];
  int weight = -1;

  if (map->matrix[from][to] == 1) {
    weight = typeWeight(a->type, b->type);
    if (abs(a->col - b->col) == 2) {
      weight += WIDE_EDGE_COST;
    }
  }

  return weight;
}

int shortestRoute(const Map *map, Path *route) {
  int dist[MAX_NODES], prev[MAX_NODES], done[MAX_NODES];
  int reversed[ROWS];
  int i, j, u, v, weight, end, length;
  int best = INT_MAX;

  for (i = 0; i < map->nodeCount; i++) {
    dist[i] = map->nodes[i].row == 0 ? 0 : INT_MAX;
    prev[i] = -1;
    done[i] = 0;
  }

  for (i = 0; i < map->nodeCount; i++) {
    // pick the closest node that is not done yet
    u = -1;
    for (j = 0; j < map->nodeCount; j++) {
      if (done[j] == 0 && dist[j] != INT_MAX &&
          (u == -1 || dist[j] < dist[u])) {
        u = j;
      }
    }

    if (u != -1) {
      done[u] = 1;
      for (j = 0; j < map->listSize[u]; j++) {
        v = map->list[u][j];
        weight = edgeWeight(map, u, v);
        if (dist[u] + weight < dist[v]) {
          dist[v] = dist[u] + weight;
          prev[v] = u;
        }
      }
    }
  }

  end = -1;
  for (i = 0; i < map->nodeCount; i++) {
    if (map->nodes[i].row == ROWS - 1 && dist[i] < best) {
      best = dist[i];
      end = i;
    }
  }

  // walk back from the end, then flip so the route starts at the bottom
  length = 0;
  for (v = end; v != -1; v = prev[v]) {
    reversed[length] = v;
    length++;
  }
  route->length = length;
  for (i = 0; i < length; i++) {
    route->nodes[i] = reversed[length - 1 - i];
  }

  return best;
}

void printWeightedList(const Map *map) {
  int i, j, to;

  for (i = 0; i < map->nodeCount; i++) {
    printf("%2d %c ->", i, typeSymbol(map->nodes[i].type));
    for (j = 0; j < map->listSize[i]; j++) {
      to = map->list[i][j];
      printf(" %d(%d)", to, edgeWeight(map, i, to));
    }
    printf("\n");
  }
}
