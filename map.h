#ifndef MAP_H
#define MAP_H

#define ROWS 12 // floors, the first row is at the bottom
#define COLS 8
#define MAX_NODES (ROWS * COLS)
#define MAX_CHILDREN 5 // a node can only reach columns c - 2 to c + 2

#define END_MIN 3 // node count limits for the first and last rows
#define END_MAX 5

// spawn chances in percent, these must add up to 100
#define ENEMY_CHANCE 40
#define MYSTERY_CHANCE 25
#define TREASURE_CHANCE 15
#define REST_CHANCE 15
#define MERCHANT_CHANCE 5

// stops the build early instead of looping forever on a bad setting
#if END_MAX > COLS || END_MIN > END_MAX || ROWS < 2
#error "END_MAX must fit in COLS, END_MIN <= END_MAX and ROWS >= 2"
#endif
#if ENEMY_CHANCE + MYSTERY_CHANCE + TREASURE_CHANCE + REST_CHANCE +            \
        MERCHANT_CHANCE !=                                                     \
    100
#error "the spawn chances must add up to 100"
#endif

typedef enum { EMPTY, ENEMY, MYSTERY, TREASURE, REST, MERCHANT } NodeType;

typedef struct {
  int row;
  int col;
  NodeType type;
} Node;

typedef struct {
  int grid[ROWS][COLS]; // node id at each cell, -1 if empty
  Node nodes[MAX_NODES];
  int nodeCount;
  int matrix[MAX_NODES][MAX_NODES];  // adjacency matrix
  int list[MAX_NODES][MAX_CHILDREN]; // adjacency list, sorted by column
  int listSize[MAX_NODES];
} Map;

// builds a random map that follows every generation rule
void generateMap(Map *map);

char typeSymbol(NodeType type);
const char *typeName(NodeType type);

void printNodeTable(const Map *map);
void printAdjacencyList(const Map *map);
void printAdjacencyMatrix(const Map *map);

#endif
