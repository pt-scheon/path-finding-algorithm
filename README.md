# Path Finding Algorithm

Shortest-path programs in C, built up step by step, from a general
Dijkstra's algorithm to a full campus route finder.

## How to run

```bash
gcc -Wall -o dijkstra dijkstra.c
./dijkstra
```

Every file runs the same way, for example:

```bash
gcc -Wall -o campus_map campus_map.c
./campus_map
```

## How Dijkstra's algorithm works

1. Set every place's distance to infinity, except the start, which is 0.
2. Pick the closest place that isn't finished yet and mark it finished.
3. For each road out of it, check whether going through it gives a shorter
   distance to the place on the other end. If so, save the new distance and
   remember where it came from.
4. Repeat until every reachable place is finished, then follow the
   "came from" links backwards from the end to get the route.

## Log

| Day | File | What it does |
|---|---|---|
| 1 | `dijkstra.c` | Enter your own map of places and roads, then find the shortest route between any two, printing each step |
| 2 | `campus_map.c` | Same algorithm with a campus map built in (60 places, 66 roads), so you only enter start and end |
| 3 | `campus_path.c` | Nirma University campus route finder: named buildings and junctions, updated road distances, `list` to see all places, and walking time |

More programs are added day by day.
