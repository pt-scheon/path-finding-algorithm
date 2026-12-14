#include <stdio.h>
#include <stdlib.h>

#define NODES 60
#define PATHS 66
#define INF 1000000

/* A road between node a and node b, w metres long */
struct path {
    int a, b, w;
};

/* Campus map: every road as {start, end, distance} */
struct path map[PATHS] = {
    {1, 2, 39}, {2, 3, 249}, {3, 4, 437}, {2, 5, 115}, {3, 10, 105}, {6, 7, 52},
    {7, 8, 100}, {8, 9, 41}, {9, 38, 15}, {38, 10, 92}, {10, 11, 190}, {11, 12, 243},
    {13, 14, 77}, {14, 15, 103}, {15, 16, 41}, {16, 17, 111}, {10, 17, 114}, {17, 23, 79},
    {23, 31, 77}, {11, 18, 133}, {18, 24, 73}, {24, 35, 77}, {35, 37, 156}, {23, 49, 8},
    {23, 50, 10}, {23, 24, 177}, {7, 14, 105}, {14, 20, 56}, {20, 27, 100}, {20, 45, 13},
    {20, 46, 15}, {46, 47, 81}, {47, 21, 10}, {21, 22, 40}, {22, 42, 59}, {8, 39, 24},
    {39, 15, 81}, {9, 40, 25}, {40, 16, 81}, {21, 28, 100}, {22, 48, 11}, {48, 29, 90},
    {26, 27, 81}, {27, 28, 106}, {28, 53, 16}, {53, 29, 24}, {29, 30, 63}, {30, 31, 47},
    {31, 32, 45}, {32, 33, 39}, {33, 54, 18}, {54, 34, 16}, {34, 35, 70}, {30, 56, 40},
    {56, 55, 16}, {18, 43, 13}, {43, 19, 130}, {41, 19, 48}, {19, 44, 7}, {44, 52, 93},
    {36, 59, 25}, {32, 57, 46}, {33, 58, 46}, {34, 36, 23}, {36, 60, 81}, {25, 51, 27}
};

/* Read one whole number; quit cleanly if the input is not a number. */
int readInt(void)
{
    int x;
    if (scanf("%d", &x) != 1) {
        printf("\nPlease enter whole numbers only.\n");
        exit(1);
    }
    return x;
}

/* Fill the adjacency matrix from the list of roads (roads go both ways). */
void loadMap(int matrix[NODES + 1][NODES + 1], struct path *p)
{
    int i, j;
    for (i = 1; i <= NODES; i++) {
        for (j = 1; j <= NODES; j++) {
            matrix[i][j] = 0;
        }
    }
    for (i = 0; i < PATHS; i++) {
        matrix[(p + i)->a][(p + i)->b] = (p + i)->w;
        matrix[(p + i)->b][(p + i)->a] = (p + i)->w;
    }
}

/* Follow the cameFrom links back from the destination and print the route. */
void printRoute(int *cameFrom, int destination)
{
    int route[NODES + 1], length = 0, i, node;

    for (node = destination; node != 0; node = cameFrom[node]) {
        route[length++] = node;
    }
    printf("Route: ");
    for (i = length - 1; i >= 0; i--) {
        printf("%d%s", route[i], i > 0 ? " to " : "\n");
    }
}

int main()
{
    int matrix[NODES + 1][NODES + 1], shortest[NODES + 1], cameFrom[NODES + 1], done[NODES + 1];
    int i, j, step, now, smallest, source, destination;

    loadMap(matrix, map);
    printf("Campus map loaded: %d places, %d roads.\n", NODES, PATHS);

    while (1) {
        do {
            printf("\nEnter START node (1 to %d, 0 to exit): ", NODES);
            source = readInt();
        } while (source < 0 || source > NODES);

        if (source == 0) {
            break;
        }

        do {
            printf("Enter END node: ");
            destination = readInt();
        } while (destination < 1 || destination > NODES);

        printf("\nSearching from node %d\n", source);

        /* Dijkstra's algorithm */
        for (i = 1; i <= NODES; i++) {
            shortest[i] = INF;
            cameFrom[i] = 0;
            done[i] = 0;
        }
        shortest[source] = 0;

        for (step = 1; step <= NODES; step++) {
            /* pick the closest node not finished yet */
            now = 0;
            smallest = INF;
            for (i = 1; i <= NODES; i++) {
                if (done[i] == 0 && shortest[i] < smallest) {
                    smallest = shortest[i];
                    now = i;
                }
            }
            if (now == 0) {
                break;
            }
            done[now] = 1;
            printf("  Step %d: go to node %d (distance %d)\n", step, now, shortest[now]);

            /* see if going through it gives a shorter way to its neighbours */
            for (j = 1; j <= NODES; j++) {
                if (matrix[now][j] != 0 && done[j] == 0 &&
                    shortest[now] + matrix[now][j] < shortest[j]) {
                    shortest[j] = shortest[now] + matrix[now][j];
                    cameFrom[j] = now;
                    printf("          better way to node %d: distance %d\n", j, shortest[j]);
                }
            }
        }

        if (shortest[destination] == INF) {
            printf("No route from node %d to node %d.\n", source, destination);
        } else {
            printf("Shortest distance: %d\n", shortest[destination]);
            printRoute(cameFrom, destination);
        }
    }

    return 0;
}
