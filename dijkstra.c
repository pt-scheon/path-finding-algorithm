#include <stdio.h>
#include <stdlib.h>

#define MAXN 20
#define INF 1000000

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

int main()
{
    int matrix[MAXN + 1][MAXN + 1] = {0};
    int shortest[MAXN + 1], cameFrom[MAXN + 1], done[MAXN + 1], route[MAXN + 1];
    int totalNodes, count, maxPaths, saved, a, b, w;
    int i, j, step, now, smallest, source, destination, length, node;

    do {
        printf("How many nodes (places)? (2 to %d): ", MAXN);
        totalNodes = readInt();
    } while (totalNodes < 2 || totalNodes > MAXN);

    maxPaths = totalNodes * (totalNodes - 1) / 2;

    do {
        printf("How many paths? (1 to %d): ", maxPaths);
        count = readInt();
    } while (count < 1 || count > maxPaths);

    printf("Enter each path as:  start  end  distance\n");
    printf("Example: 1 2 7  means a road between node 1 and node 2 of length 7\n\n");

    saved = 0;
    while (saved < count) {
        printf("Path %d: ", saved + 1);
        a = readInt();
        b = readInt();
        w = readInt();

        if (a < 1 || a > totalNodes || b < 1 || b > totalNodes) {
            printf("Wrong node number! Use 1 to %d.\n", totalNodes);
        } else if (a == b) {
            printf("A road cannot start and end at the same node.\n");
        } else if (w <= 0) {
            printf("Distance must be more than 0.\n");
        } else if (matrix[a][b] != 0) {
            printf("This path is already entered! Enter a different one.\n");
        } else {
            matrix[a][b] = w;
            matrix[b][a] = w;
            saved++;
        }
    }

    printf("\nSaved paths (%d):\n", count);
    for (i = 1; i <= totalNodes; i++) {
        for (j = i + 1; j <= totalNodes; j++) {
            if (matrix[i][j] != 0) {
                printf("  Node %d to Node %d  (distance %d)\n", i, j, matrix[i][j]);
            }
        }
    }

    while (1) {
        do {
            printf("\nEnter START node (0 to exit): ");
            source = readInt();
        } while (source < 0 || source > totalNodes);

        if (source == 0) {
            break;
        }

        do {
            printf("Enter END node: ");
            destination = readInt();
        } while (destination < 1 || destination > totalNodes);

        printf("\nSearching from node %d\n", source);

        /* Dijkstra's algorithm */
        for (i = 1; i <= totalNodes; i++) {
            shortest[i] = INF;
            cameFrom[i] = 0;
            done[i] = 0;
        }
        shortest[source] = 0;

        for (step = 1; step <= totalNodes; step++) {
            /* pick the closest node not finished yet */
            now = 0;
            smallest = INF;
            for (i = 1; i <= totalNodes; i++) {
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
            for (j = 1; j <= totalNodes; j++) {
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
            printf("Route: ");
            length = 0;
            for (node = destination; node != 0; node = cameFrom[node]) {
                route[length++] = node;
            }
            for (i = length - 1; i >= 0; i--) {
                printf("%d%s", route[i], i > 0 ? " to " : "\n");
            }
        }
    }

    return 0;
}
