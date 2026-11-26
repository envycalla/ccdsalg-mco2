#ifndef PATH_H
#define PATH_H

#include "map.h"

// a route from the first row going up, one node per row
typedef struct {
  int nodes[ROWS];
  int length;
} Path;

#endif
