#include "map.h"
#include <stdio.h>
#include <stdlib.h>

static int randomRange(int lo, int hi) { return lo + rand() % (hi - lo + 1); }

static NodeType randomType(void) {
  int roll = rand() % 100;
  NodeType type;

  if (roll < ENEMY_CHANCE) {
    type = ENEMY;
  } else if (roll < ENEMY_CHANCE + MYSTERY_CHANCE) {
    type = MYSTERY;
  } else if (roll < ENEMY_CHANCE + MYSTERY_CHANCE + TREASURE_CHANCE) {
    type = TREASURE;
  } else if (roll < 100 - MERCHANT_CHANCE) {
    type = REST;
  } else {
    type = MERCHANT;
  }

  return type;
}

static void clearMap(Map *map) {
  int r, c, i, j;

  for (r = 0; r < ROWS; r++) {
    for (c = 0; c < COLS; c++) {
      map->grid[r][c] = -1;
    }
  }
  for (i = 0; i < MAX_NODES; i++) {
    map->listSize[i] = 0;
    for (j = 0; j < MAX_NODES; j++) {
      map->matrix[i][j] = 0;
    }
  }
  map->nodeCount = 0;
}

static void addNode(Map *map, int row, int col) {
  map->grid[row][col] = map->nodeCount;
  map->nodes[map->nodeCount].row = row;
  map->nodes[map->nodeCount].col = col;
  map->nodes[map->nodeCount].type = EMPTY;
  map->nodeCount++;
}

static void addEdge(Map *map, int from, int to) {
  map->matrix[from][to] = 1;
  map->list[from][map->listSize[from]] = to;
  map->listSize[from]++;
}

// picks the children of every node in a row, which also creates the nodes of
// the next row. the scan flips direction every row since always going left
// to right pushes the whole map to the right side
static void connectRow(Map *map, int row) {
  int i, c, k, lo, hi, count, picked, minPick, maxPick;
  int chosen[COLS];
  int leftToRight = row % 2 == 0;
  int bound = leftToRight ? 0 : COLS - 1;

  for (i = 0; i < COLS; i++) {
    c = leftToRight ? i : COLS - 1 - i;
    if (map->grid[row][c] != -1) {
      lo = c - 2 > 0 ? c - 2 : 0;
      hi = c + 2 < COLS - 1 ? c + 2 : COLS - 1;
      // going past the bound would cross an edge of the previous node
      if (leftToRight && lo < bound) {
        lo = bound;
      } else if (!leftToRight && hi > bound) {
        hi = bound;
      }
      // mostly one child so the rows do not keep getting wider
      k = rand() % 100;
      count = k < 60 ? 1 : (k < 92 ? 2 : 3);
      if (count > hi - lo + 1) {
        count = hi - lo + 1;
      }

      // children must be unique so keep picking until enough are marked
      for (k = 0; k < COLS; k++) {
        chosen[k] = 0;
      }
      picked = 0;
      while (picked < count) {
        k = randomRange(lo, hi);
        if (chosen[k] == 0) {
          chosen[k] = 1;
          picked++;
        }
      }

      minPick = hi;
      maxPick = lo;
      for (k = lo; k <= hi; k++) {
        if (chosen[k] == 1) {
          if (map->grid[row + 1][k] == -1) {
            addNode(map, row + 1, k);
          }
          addEdge(map, map->grid[row][c], map->grid[row + 1][k]);
          minPick = k < minPick ? k : minPick;
          maxPick = k > maxPick ? k : maxPick;
        }
      }
      // the outermost child in the scan direction becomes the new bound
      bound = leftToRight ? maxPick : minPick;
    }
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

static void buildLayout(Map *map) {
  int r, i, count, pick;

  clearMap(map);

  count = randomRange(END_MIN, END_MAX);
  i = 0;
  while (i < count) {
    pick = rand() % COLS;
    if (map->grid[0][pick] == -1) {
      addNode(map, 0, pick);
      i++;
    }
  }

  for (r = 0; r < ROWS - 1; r++) {
    connectRow(map, r);
  }
}

// nodes are created in the order they were picked, so this gives them new ids
// from the bottom row up and left to right
static void renumber(Map *map) {
  static Map old;
  int newId[MAX_NODES];
  int r, c, i, j, id;

  old = *map;
  id = 0;
  for (r = 0; r < ROWS; r++) {
    for (c = 0; c < COLS; c++) {
      if (old.grid[r][c] != -1) {
        newId[old.grid[r][c]] = id;
        map->grid[r][c] = id;
        map->nodes[id] = old.nodes[old.grid[r][c]];
        id++;
      }
    }
  }

  for (i = 0; i < old.nodeCount; i++) {
    map->listSize[newId[i]] = old.listSize[i];
    for (j = 0; j < old.listSize[i]; j++) {
      map->list[newId[i]][j] = newId[old.list[i][j]];
    }
    for (j = 0; j < old.nodeCount; j++) {
      map->matrix[newId[i]][newId[j]] = old.matrix[i][j];
    }
  }
}

// rest, treasure and merchant nodes cannot lead into the same type
static int repeatsOnEdge(NodeType a, NodeType b) {
  return a == b && (a == REST || a == TREASURE || a == MERCHANT);
}

// checks if giving node id this type would repeat a type with any neighbor
static int isBlocked(const Map *map, int id, NodeType type) {
  int i;
  int blocked = 0;

  for (i = 0; i < map->nodeCount && blocked == 0; i++) {
    if (map->matrix[i][id] == 1 && repeatsOnEdge(map->nodes[i].type, type)) {
      blocked = 1;
    }
  }
  // every node below the top row leads into a rest node
  if (map->nodes[id].row == ROWS - 2 && type == REST) {
    blocked = 1;
  }

  return blocked;
}

void generateMap(Map *map) {
  int i, count;

  // the last row can end up too wide or too narrow, so start over when it does
  do {
    buildLayout(map);
    count = rowCount(map, ROWS - 1);
  } while (count < END_MIN || count > END_MAX);

  renumber(map);

  // ids go up row by row, so every parent already has its type here
  for (i = 0; i < map->nodeCount; i++) {
    if (map->nodes[i].row == 0) {
      map->nodes[i].type = ENEMY;
    } else if (map->nodes[i].row == ROWS - 1) {
      map->nodes[i].type = REST;
    } else {
      do {
        map->nodes[i].type = randomType();
      } while (isBlocked(map, i, map->nodes[i].type));
    }
  }
}

char typeSymbol(NodeType type) {
  char symbols[] = {'.', 'E', '?', 'T', 'R', '$'};
  return symbols[type];
}

const char *typeName(NodeType type) {
  const char *names[] = {"Empty",    "Enemy", "Mystery",
                         "Treasure", "Rest",  "Merchant"};
  return names[type];
}

void printNodeTable(const Map *map) {
  int r, c, id;

  printf("Legend: E = Enemy, ? = Mystery, T = Treasure, R = Rest, "
         "$ = Merchant\n");
  printf("Each cell shows the node type and its id.\n\n");
  printf("     ");
  for (c = 0; c < COLS; c++) {
    printf("   C%-3d", c + 1);
  }
  printf("\n");

  // the top floor is printed first so the map reads from bottom to top
  for (r = ROWS - 1; r >= 0; r--) {
    printf("F%-3d ", r + 1);
    for (c = 0; c < COLS; c++) {
      id = map->grid[r][c];
      if (id == -1) {
        printf("   .   ");
      } else {
        printf("  %c%-3d ", typeSymbol(map->nodes[id].type), id);
      }
    }
    printf("\n");
  }
}

void printAdjacencyList(const Map *map) {
  int i, j;
  const Node *node;

  for (i = 0; i < map->nodeCount; i++) {
    node = &map->nodes[i];
    printf("%2d (F%d C%d %-8s) ->", i, node->row + 1, node->col + 1,
           typeName(node->type));
    for (j = 0; j < map->listSize[i]; j++) {
      printf(" %d", map->list[i][j]);
    }
    printf("\n");
  }
}

void printAdjacencyMatrix(const Map *map) {
  int i, j;

  printf("    ");
  for (j = 0; j < map->nodeCount; j++) {
    printf("%3d", j);
  }
  printf("\n");

  for (i = 0; i < map->nodeCount; i++) {
    printf("%3d ", i);
    for (j = 0; j < map->nodeCount; j++) {
      printf("%3d", map->matrix[i][j]);
    }
    printf("\n");
  }
}
