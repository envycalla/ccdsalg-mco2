CCDSALG/GDDASGO Term 1, AY 2026 - 2027

# MCO 2 Documentation - Map Generation and Traversal

## 1. Overview

The program builds a random 12 floor by 8 column map following the rules in the specifications, prints it as a node table, an adjacency list and an adjacency matrix, then uses depth-first search (DFS) and breadth-first search (BFS) to find four routes from the first floor to the last:

| Route | What it looks for |
|---|---|
| Most treasure | the route with the most Treasure nodes |
| Most mystery | the route with the most Mystery nodes |
| Safest | the route with the fewest Enemy nodes |
| Most dangerous | the route with the most Enemy nodes |

For the bonus, every edge is given a weight and Dijkstra's algorithm finds the cheapest route to the last floor.

---

## 2. Source Files

| FILE | DESCRIPTION |
|---|---|
| map.h / map.c | map structure, map generation, node table, adjacency list and adjacency matrix |
| path.h | route type shared by the stack and queue |
| stack.h / stack.c | growable array stack used by DFS |
| queue.h / queue.c | growable circular queue used by BFS |
| search.h / search.c | DFS and BFS for the four routes |
| shortest.h / shortest.c | edge weights and Dijkstra's algorithm for the bonus |
| main.c | reads the seed, prints the map, runs and times every search |
| tests/test_map.c | checks every map rule and search result over 5000 seeds |

### How to compile

```
gcc -Wall -Wextra -std=c99 -o main main.c map.c search.c stack.c queue.c shortest.c
gcc -Wall -Wextra -std=c99 -o test_map tests/test_map.c map.c search.c stack.c queue.c shortest.c
```

### How to run

```
./main
Enter seed (0 for a random map): 2026
```

Entering 0 picks a seed from the current time. The seed is always printed, so any map can be generated again by entering the same seed. The full output for seed 2026 is in `sample-output-2026.txt`.

---

## 3. Map Generation

The map is built one floor at a time, from the bottom up.

1. The first floor gets 3 to 5 nodes in random columns.
2. Every node on a floor picks 1 to 3 unique children on the next floor, within 2 columns of itself. A node usually picks one child (60%), sometimes two (32%) and rarely three (8%), which keeps the floors around 4 nodes wide. Any child that does not exist yet is created, so every node above the first floor has at least one parent and every node below the last floor has at least one child.
3. To keep edges from crossing, the nodes on a floor are visited in order and each one cannot pick a column past the outermost child of the node before it. The visiting order flips every floor (left to right, then right to left). Going left to right every time slowly pushed the whole map to the right side, and alternating cancels that out.
4. If the last floor does not end up with 3 to 5 nodes, the whole layout is thrown away and built again.
5. Node ids are given from the bottom floor up, left to right.
6. Types are assigned in id order, so the parents of a node always have their type first. First floor nodes are Enemy and last floor nodes are Rest. Every other node rolls Enemy 40%, Mystery 25%, Treasure 15%, Rest 15% or Merchant 5%, and rolls again if it would make a Rest, Treasure or Merchant node follow a parent of the same type. The floor below the last cannot be Rest, since all of its children are Rest.

Edges only go up one floor, so no edge is horizontal.

---

## 4. Traversal Algorithms

Both searches look at every route from a first floor node to a last floor node, score each finished route by counting the node type its goal cares about, and keep the best one. A route is stored as the list of node ids it has visited so far.

* **DFS** keeps the routes on a stack. It pops a route, and if it has not reached the last floor yet, it pushes one longer route for every child of its last node. This follows one route all the way up before backing up to try the next one.
* **BFS** keeps the routes on a queue. It takes the route at the front and adds the longer routes at the back, so every route grows one floor at a time.

When two routes tie, the one found first is kept. Both searches check the same number of routes, so they always agree on the best score, though on a tie they can return different routes.

---

## 5. Results (seed 2026)

```
        C1     C2     C3     C4     C5     C6     C7     C8
F12     .     R55     .      .     R56     .     R57    R58
F11    ?51    T52     .      .     E53     .     T54     .
F10    E46     .      .     R47    R48     .     E49    R50
F9     $41    E42    E43     .     T44    E45     .      .
F8     T37     .      .     T38    ?39    T40     .      .
F7     E31    ?32    ?33    ?34    R35     .      .     $36
F6      .     E26    E27    E28    ?29     .     E30     .
F5     R20    E21    E22     .     E23    E24     .     E25
F4      .     T14    T15    E16    E17     .     T18    ?19
F3      .     ?10    $11     .     E12     .     E13     .
F2      .      .     R5     E6     T7     R8      .     R9
F1     E0     E1      .      .     E2      .     E3     E4
```

Legend: E = Enemy, ? = Mystery, T = Treasure, R = Rest, $ = Merchant. The number beside each letter is the node id.

This map has 59 nodes and 199 routes from the first floor to the last.

### Routes generated

DFS and BFS returned the same route for every goal on this map.

| Route | Count | Route found (DFS and BFS) |
|---|:---:|---|
| Most treasure | 4 Treasure | E2 -> T7 -> E12 -> T18 -> E23 -> E28 -> ?32 -> T38 -> E42 -> R47 -> T52 -> R55 |
| Most mystery | 3 Mystery | E0 -> R5 -> $11 -> E17 -> E23 -> ?29 -> ?34 -> ?39 -> E43 -> R47 -> T52 -> R55 |
| Safest | 4 Enemy | E0 -> R5 -> ?10 -> T14 -> R20 -> E26 -> E31 -> T37 -> $41 -> E46 -> ?51 -> R55 |
| Most dangerous | 6 Enemy | E0 -> R5 -> ?10 -> E16 -> E21 -> E27 -> E31 -> T37 -> $41 -> E46 -> ?51 -> R55 |

### Comparative runtimes

One search takes only microseconds, which is below what `clock()` can measure, so each search is run 2000 times and the average is reported. The programs were compiled with the commands in Section 2 and run on an AMD Ryzen 7 5700X.

| Route | DFS (us) | BFS (us) |
|---|---:|---:|
| Most treasure | 27.252 | 25.145 |
| Most mystery | 26.546 | 25.157 |
| Safest | 27.003 | 25.116 |
| Most dangerous | 26.403 | 25.242 |

The same comparison on other seeds, from separate runs:

| Seed | Routes | Route | DFS (us) | BFS (us) |
|:---:|---:|---|---:|---:|
| 42 | 74 | Most treasure | 10.860 | 10.155 |
| 42 | 74 | Safest | 10.576 | 10.307 |
| 777 | 231 | Most treasure | 24.198 | 22.877 |
| 777 | 231 | Safest | 23.555 | 23.466 |
| 213 | 1374 | Most treasure | 130.663 | 126.297 |
| 213 | 1374 | Safest | 132.145 | 124.500 |

### Analysis

Both searches visit every partial route exactly once, so their running time depends on the number of routes in the map. The goal only changes which node type is counted, which is why the four goals take almost the same time on the same map, and why seed 213, with 1374 routes, takes around 5 times longer than seed 2026 with 199 routes.

BFS came out slightly faster than DFS on most maps, by up to about 8%, though on seed 7 DFS was faster for two of the goals. Both do the same amount of work (one copy of a route per push or enqueue), so a gap this small is most likely memory access effects and timing noise. The bigger difference between them is memory. DFS only ever holds about one route per floor plus the siblings waiting to be explored, while BFS holds every route of the current floor at once, so on the last floor its queue holds all 199 routes for seed 2026, and all 1374 for seed 213.

On a map like this one, where every route has exactly one node per floor, neither search has an advantage in finding the best route sooner, since the best route can only be known after every route is checked.

---

## 6. Bonus: Weighted Routes

Each edge is weighted using the table in the specifications, plus 1 if the edge spans 2 columns:

| Path | Weight |
|---|:---:|
| Enemy -> any node, any node -> Enemy | 1 |
| Treasure -> Mystery, Mystery -> Treasure | 1 |
| Treasure -> Rest/Merchant, Rest/Merchant -> Treasure/Mystery | 2 |
| Mystery -> Rest/Merchant | 3 |
| Rest -> Merchant, Merchant -> Rest | 4 |
| Mystery -> Mystery (not in the table) | 1 |

Mystery -> Mystery is not listed in the specifications, so it is given the lowest weight, 1. This can be changed with `MYSTERY_TO_MYSTERY` in `shortest.h`. Rest -> Rest, Treasure -> Treasure and Merchant -> Merchant never occur because of the generation rules.

Dijkstra's algorithm starts from every first floor node at a cost of 0 and returns the cheapest route that reaches the last floor. The program also reports whether that route stays within the cost limit of 18 (`COST_LIMIT` in `shortest.h`).

For seed 2026, the shortest route costs 13, which is within the limit:

```
E3 -> R9 -> E13 -> T18 -> E23 -> ?29 -> ?34 -> ?39 -> T44 -> R48 -> E53 -> R56
```

---

## 7. Testing

`tests/test_map.c` generates 5000 maps and checks, for each one:

* the first and last floors have 3 to 5 nodes, all Enemy and all Rest
* every middle floor has at least one node
* every edge goes up exactly one floor and spans at most 2 columns
* no two edges cross, and the children of a node are unique
* no Rest, Treasure or Merchant node follows a parent of the same type
* every node below the top has a child, and every node above the bottom has a parent
* the adjacency matrix and adjacency list hold the same edges
* DFS and BFS both find the best score, computed separately floor by floor, and both check every route
* every returned route follows real edges and its score matches its nodes
* every edge weight matches the table, and Dijkstra's cost matches a separate floor by floor minimum

The stack and queue are also tested on their own, including the queue growing after it has wrapped around. All tests pass. The tests also passed with the grid changed to 15 x 7, 6 x 5 and 3 x 5.
