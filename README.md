# MCO2: Map Generation and Traversal

## Group Members

| Name | Section |
|---|---|
| Gabotero, Justin | S40 |

## Description

Generates a random 12 x 8 map following the specification, then uses depth-first and breadth-first search to find the routes with the most treasure, the most mystery, the fewest enemies (safest) and the most enemies (most dangerous). For the bonus, it also finds the cheapest route using edge weights.

## Running

```
gcc -Wall -Wextra -std=c99 -o main main.c map.c search.c stack.c queue.c shortest.c
./main
```

The program asks for a seed. Enter 0 for a random map, or any other number to get the same map again.

## Expected Output

1. The seed used
2. Node table showing each node's type and id by floor and column
3. Adjacency list and adjacency matrix
4. DFS and BFS results: the best count, route and average time for each goal
5. Runtime comparison of DFS and BFS
6. Bonus: edge weights and the shortest route with its cost

A full sample is in `docs/sample-output-2026.txt`.
