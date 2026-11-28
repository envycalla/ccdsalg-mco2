// checks the map rules and the searches over many random seeds
// build from the mco2 folder:
// gcc -Wall -Wextra -std=c99 -o test_map tests/test_map.c map.c
//     search.c stack.c queue.c shortest.c
#include "../map.h"
#include "../queue.h"
#include "../search.h"
#include "../shortest.h"
#include "../stack.h"
#include <stdio.h>
#include <stdlib.h>

#define SEEDS 5000

static int failures = 0;

static void check(int ok, const char *what, unsigned seed) {
  if (!ok) {
    if (failures < 20) {
      printf("FAIL (seed %u): %s\n", seed, what);
    }
    failures++;
  }
}

static int rowCount(const Map *map, int row) {
  int c;
  int count = 0;

  for (c = 0; c < COLS; c++) {
    if (map->grid[row][c] != -1) {
      count++;
    }
  }

  return count;
}

static void checkRows(const Map *map, unsigned seed) {
  int r, i, first, last;

  first = rowCount(map, 0);
  last = rowCount(map, ROWS - 1);
  check(first >= END_MIN && first <= END_MAX, "first row has 3 to 5 nodes",
        seed);
  check(last >= END_MIN && last <= END_MAX, "last row has 3 to 5 nodes", seed);
  for (r = 1; r < ROWS - 1; r++) {
    check(rowCount(map, r) >= 1, "middle row has at least one node", seed);
  }

  for (i = 0; i < map->nodeCount; i++) {
    if (map->nodes[i].row == 0) {
      check(map->nodes[i].type == ENEMY, "first row is all enemies", seed);
    } else if (map->nodes[i].row == ROWS - 1) {
      check(map->nodes[i].type == REST, "last row is all rest", seed);
    } else {
      check(map->nodes[i].type != EMPTY, "every node has a type", seed);
    }
    check(map->grid[map->nodes[i].row][map->nodes[i].col] == i,
          "grid and node positions agree", seed);
    // ids go up by row, then by column
    if (i > 0) {
      check(map->nodes[i - 1].row < map->nodes[i].row ||
                (map->nodes[i - 1].row == map->nodes[i].row &&
                 map->nodes[i - 1].col < map->nodes[i].col),
            "ids are in row order", seed);
    }
  }
}

static void checkEdges(const Map *map, unsigned seed) {
  int i, j, k, from, to, a, b, x, y, sum, parents;
  const Node *u, *v;

  for (i = 0; i < map->nodeCount; i++) {
    u = &map->nodes[i];
    sum = 0;
    for (j = 0; j < map->nodeCount; j++) {
      sum += map->matrix[i][j];
    }
    check(sum == map->listSize[i], "matrix and list have the same edges", seed);
    if (u->row < ROWS - 1) {
      check(map->listSize[i] >= 1, "every node below the top has a child",
            seed);
    } else {
      check(map->listSize[i] == 0, "top row has no children", seed);
    }

    parents = 0;
    for (j = 0; j < map->nodeCount; j++) {
      parents += map->matrix[j][i];
    }
    if (u->row > 0) {
      check(parents >= 1, "every node above the bottom has a parent", seed);
    }

    for (j = 0; j < map->listSize[i]; j++) {
      to = map->list[i][j];
      v = &map->nodes[to];
      check(map->matrix[i][to] == 1, "list edge is in the matrix", seed);
      check(v->row == u->row + 1, "edges go up exactly one row", seed);
      check(abs(v->col - u->col) <= 2, "edges span at most 2 columns", seed);
      check(!(u->type == v->type &&
              (u->type == REST || u->type == TREASURE || u->type == MERCHANT)),
            "rest, treasure and merchant do not repeat", seed);
      for (k = j + 1; k < map->listSize[i]; k++) {
        check(map->list[i][k] != to, "children are unique", seed);
      }
    }
  }

  // two edges between the same rows cross when their ends swap order
  for (from = 0; from < map->nodeCount; from++) {
    for (j = 0; j < map->listSize[from]; j++) {
      for (i = from + 1; i < map->nodeCount; i++) {
        for (k = 0; k < map->listSize[i]; k++) {
          if (map->nodes[i].row == map->nodes[from].row) {
            a = map->nodes[from].col;
            b = map->nodes[i].col;
            x = map->nodes[map->list[from][j]].col;
            y = map->nodes[map->list[i][k]].col;
            check(!((a < b && x > y) || (a > b && x < y)), "edges never cross",
                  seed);
          }
        }
      }
    }
  }
}

// best score by counting up the rows, written separately from the searches
static void bestByRows(const Map *map, NodeType type, int *most, int *least) {
  int high[MAX_NODES], low[MAX_NODES];
  int i, j, to, add;

  for (i = 0; i < map->nodeCount; i++) {
    high[i] = -1;
    low[i] = MAX_NODES;
  }
  for (i = 0; i < map->nodeCount; i++) {
    add = map->nodes[i].type == type;
    if (map->nodes[i].row == 0) {
      high[i] = add;
      low[i] = add;
    }
    for (j = 0; j < map->listSize[i]; j++) {
      to = map->list[i][j];
      add = map->nodes[to].type == type;
      if (high[i] + add > high[to]) {
        high[to] = high[i] + add;
      }
      if (low[i] + add < low[to]) {
        low[to] = low[i] + add;
      }
    }
  }

  *most = -1;
  *least = MAX_NODES;
  for (i = 0; i < map->nodeCount; i++) {
    if (map->nodes[i].row == ROWS - 1) {
      *most = high[i] > *most ? high[i] : *most;
      *least = low[i] < *least ? low[i] : *least;
    }
  }
}

// counts every route from the first row to the last
static long countRoutes(const Map *map) {
  long ways[MAX_NODES];
  long total = 0;
  int i, j;

  for (i = 0; i < map->nodeCount; i++) {
    ways[i] = map->nodes[i].row == 0;
  }
  for (i = 0; i < map->nodeCount; i++) {
    for (j = 0; j < map->listSize[i]; j++) {
      ways[map->list[i][j]] += ways[i];
    }
    if (map->nodes[i].row == ROWS - 1) {
      total += ways[i];
    }
  }

  return total;
}

static void checkPath(const Map *map, const SearchResult *result, Goal goal,
                      unsigned seed) {
  int i, score;

  check(result->path.length == ROWS, "route visits every row", seed);
  check(map->nodes[result->path.nodes[0]].row == 0, "route starts at row 1",
        seed);
  score = 0;
  for (i = 0; i < result->path.length; i++) {
    if (i > 0) {
      check(map->matrix[result->path.nodes[i - 1]][result->path.nodes[i]] == 1,
            "route only follows edges", seed);
    }
    if (map->nodes[result->path.nodes[i]].type == countedType(goal)) {
      score++;
    }
  }
  check(score == result->score, "route score matches its nodes", seed);
}

static void checkSearches(const Map *map, unsigned seed) {
  SearchResult dfs, bfs;
  int goal, most, least, expected;
  long routes = countRoutes(map);

  for (goal = 0; goal < GOAL_COUNT; goal++) {
    dfs = depthFirstSearch(map, (Goal)goal);
    bfs = breadthFirstSearch(map, (Goal)goal);
    bestByRows(map, countedType((Goal)goal), &most, &least);
    expected = goal == SAFEST ? least : most;

    check(dfs.score == expected, "dfs finds the best score", seed);
    check(bfs.score == expected, "bfs finds the best score", seed);
    check(dfs.checked == routes, "dfs checks every route", seed);
    check(bfs.checked == routes, "bfs checks every route", seed);
    checkPath(map, &dfs, (Goal)goal, seed);
    checkPath(map, &bfs, (Goal)goal, seed);
  }
}

// cheapest cost to the last row by going up the rows, written apart from
// the dijkstra version
static int cheapestByRows(const Map *map) {
  int cost[MAX_NODES];
  int i, j, to, weight;
  int best = -1;

  for (i = 0; i < map->nodeCount; i++) {
    cost[i] = map->nodes[i].row == 0 ? 0 : -1;
  }
  for (i = 0; i < map->nodeCount; i++) {
    for (j = 0; j < map->listSize[i]; j++) {
      to = map->list[i][j];
      weight = cost[i] + edgeWeight(map, i, to);
      if (cost[to] == -1 || weight < cost[to]) {
        cost[to] = weight;
      }
    }
    if (map->nodes[i].row == ROWS - 1 && (best == -1 || cost[i] < best)) {
      best = cost[i];
    }
  }

  return best;
}

static void checkShortest(const Map *map, unsigned seed) {
  Path route;
  int i, j, weight, cost, total;

  for (i = 0; i < map->nodeCount; i++) {
    for (j = 0; j < map->listSize[i]; j++) {
      weight = edgeWeight(map, i, map->list[i][j]);
      check(weight >= 1 && weight <= 5, "edge weight is between 1 and 5", seed);
    }
  }
  check(edgeWeight(map, 0, 0) == -1, "missing edge has no weight", seed);

  cost = shortestRoute(map, &route);
  check(cost == cheapestByRows(map), "shortest route has the lowest cost",
        seed);
  check(route.length == ROWS, "shortest route visits every row", seed);
  check(map->nodes[route.nodes[0]].row == 0, "shortest route starts at row 1",
        seed);
  total = 0;
  for (i = 1; i < route.length; i++) {
    weight = edgeWeight(map, route.nodes[i - 1], route.nodes[i]);
    check(weight != -1, "shortest route only follows edges", seed);
    total += weight;
  }
  check(total == cost, "shortest route cost adds up", seed);
}

static void testWeights(void) {
  static Map map;
  NodeType types[] = {ENEMY, MYSTERY, TREASURE, REST, MERCHANT};
  // expected weights from the table, rows are the from type
  int expected[5][5] = {{1, 1, 1, 1, 1},
                        {1, MYSTERY_TO_MYSTERY, 1, 3, 3},
                        {1, 1, -1, 2, 2},
                        {1, 2, 2, -1, 4},
                        {1, 2, 2, 4, -1}};
  int a, b, ok;

  // a made up two node map so every type pair can be tried
  ok = 1;
  map.nodeCount = 2;
  map.nodes[0].row = 0;
  map.nodes[1].row = 1;
  map.matrix[0][1] = 1;
  for (a = 0; a < 5; a++) {
    for (b = 0; b < 5; b++) {
      if (expected[a][b] != -1) {
        map.nodes[0].type = types[a];
        map.nodes[1].type = types[b];
        map.nodes[0].col = 3;
        map.nodes[1].col = 4;
        ok = ok && edgeWeight(&map, 0, 1) == expected[a][b];
        // spanning 2 columns adds one
        map.nodes[1].col = 5;
        ok = ok && edgeWeight(&map, 0, 1) == expected[a][b] + 1;
        map.nodes[1].col = 1;
        ok = ok && edgeWeight(&map, 0, 1) == expected[a][b] + 1;
      }
    }
  }
  check(ok, "edge weights match the table", 0);
}

static Path makePath(int value) {
  Path p;

  p.nodes[0] = value;
  p.length = 1;
  return p;
}

static void testStack(void) {
  Stack s;
  int i, ok;

  check(createStack(&s) == 1, "stack is created", 0);
  check(isEmpty(&s) == 1, "new stack is empty", 0);
  check(pop(&s).length == 0, "pop on empty stack gives an empty path", 0);
  // pushing past the starting capacity makes it grow
  for (i = 0; i < STACK_START * 3; i++) {
    push(&s, makePath(i));
  }
  ok = 1;
  for (i = STACK_START * 3 - 1; i >= 0; i--) {
    ok = ok && pop(&s).nodes[0] == i;
  }
  check(ok, "stack pops in reverse order after growing", 0);
  check(isEmpty(&s) == 1, "stack is empty after popping everything", 0);
  destroyStack(&s);
}

static void testQueue(void) {
  Queue q;
  int i, next, ok;

  check(createQueue(&q) == 1, "queue is created", 0);
  check(isQueueEmpty(&q) == 1, "new queue is empty", 0);
  check(dequeue(&q).length == 0, "dequeue on empty queue gives an empty path",
        0);

  // move the head forward first so the queue wraps before it grows
  for (i = 0; i < QUEUE_START / 2; i++) {
    enqueue(&q, makePath(-1));
    dequeue(&q);
  }
  for (i = 0; i < QUEUE_START * 3; i++) {
    enqueue(&q, makePath(i));
  }
  ok = 1;
  next = 0;
  while (isQueueEmpty(&q) == 0) {
    ok = ok && dequeue(&q).nodes[0] == next;
    next++;
  }
  check(ok && next == QUEUE_START * 3, "queue keeps order after wrapping", 0);
  destroyQueue(&q);
}

int main(void) {
  static Map map;
  unsigned seed;
  int t;
  long typeCount[MERCHANT + 1] = {0};
  int i;

  testStack();
  testQueue();
  testWeights();

  for (seed = 1; seed <= SEEDS; seed++) {
    srand(seed);
    generateMap(&map);
    checkRows(&map, seed);
    checkEdges(&map, seed);
    checkSearches(&map, seed);
    checkShortest(&map, seed);
    for (i = 0; i < map.nodeCount; i++) {
      typeCount[map.nodes[i].type]++;
    }
  }

  // every type should still show up even with the rerolls
  for (t = ENEMY; t <= MERCHANT; t++) {
    check(typeCount[t] > 0, "every node type appears", 0);
  }

  if (failures == 0) {
    printf("All tests passed (%d seeds).\n", SEEDS);
  } else {
    printf("%d checks failed.\n", failures);
  }

  return failures == 0 ? 0 : 1;
}
