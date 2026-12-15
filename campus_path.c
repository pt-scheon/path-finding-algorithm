#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NODES 60
#define INF 1e18
#define WALK_SPEED 1.4   /* metres per second */

typedef struct { int u, v; double w; } Edge;
typedef struct { const char *desc; double east, south; } Node;

/* Node descriptions and positions (east/south of the gate) */
const Node nodes[MAX_NODES + 1] = {
    {"", 0, 0},
    {"Road end (R1)", 12, -164},   /*n1 */
    {"Junction (R1 x R2)", 50, -154},   /*n2*/
    {"Junction (R1 x R3)", 295, -112},   /*n3*/
    {"Road end (R1)", 732, -115},   /*n4*/
    {"Road end (R2)", 50, -39},   /*n5*/
    {"Road end (R4)", 0, 0},   /* n6 */
    {"Roundabout (R12, R4, Roundabout 1)", 52, 2},   /*n7*/
    {"Junction (R14 x R4)", 152, 2},   /*n8*/
    {"Junction (R15 x R4)", 193, 2},   /*n9*/
    {"Roundabout (R3, R4, R5, R8, Roundabout 2)", 299, -7},   /*n10*/
    {"Junction (R10 x R5)", 489, -20},   /*n11*/
    {"Road end (R5)", 732, -20},   /*n12*/
    {"Road end (R6)", -28, 107},   /*n13*/
    {"Junction (R12 x R6)", 49, 107},   /*n14*/
    {"Junction (R14 x R6)", 152, 107},   /*n15*/
    {"Junction (R15 x R6)", 193, 107},   /*n16*/
    {"Junction (R6 x R8)", 304, 107},   /*n17*/
    {"Junction (R10 x R18)", 489, 113},   /*n18*/
    {"Junction (R18 x R19)", 632, 113},   /*n19*/
    {"Junction (R12 x R13)", 49, 163},   /*n20*/
    {"Junction (R13 x R16)", 154, 163},   /*n21*/
    {"Junction (R13 x R17)", 194, 163},   /*n22*/
    {"Junction (R11 x R8)", 312, 186},   /*n23*/
    {"Junction (R10 x R11)", 489, 186},   /*n24*/
    {"Road end (R24)", -88, 223},   /*n25*/
    {"Road end (R7)", -33, 263},   /*n26*/
    {"Junction (R12 x R7)", 48, 263},   /*n27*/
    {"Junction (R16 x R7)", 154, 263},   /*n28*/
    {"Junction (R17 x R7)", 194, 263},   /*n29*/
    {"Junction (R7 x R9)", 257, 263},   /*n30*/
    {"Junction (R7 x R8)", 304, 263},   /*n31*/
    {"Junction (R21 x R7)", 349, 263},   /*n32*/
    {"Junction (R22 x R7)", 388, 263},   /*n33*/
    {"Junction (R23 x R7)", 419, 263},   /*n34*/
    {"Junction (R10 x R7)", 489, 263},   /*n35*/
    {"Junction (R20 x R23)", 419, 286},   /*n36*/
    {"Road end (R10)", 489, 419},   /*n37*/
    {"Theatre", 207, -2},   /*n38*/
    {"A Block (Technology)", 149, 26},   /*n39*/
    {"B Block (Technology)", 199, 26},   /*n40*/
    {"Pharmacy", 642, 66},   /*n41*/
    {"Canteen & Bank building", 230, 111},   /*n42*/
    {"Management", 502, 113},   /*n43*/
    {"Canteen (east)", 630, 120},   /* n44 */
    {"C Block (Design / Arch. & Planning)", 62, 166},   /*n45*/
    {"Doctoral Studies", 64, 161},   /*n46*/
    {"Workshop", 145, 159},   /*n47*/
    {"D Block (Technology)", 199, 173},   /*n48*/
    {"Central building (W / E)", 319, 183},   /*n49*/
    {"Law", 319, 193},   /*n50*/
    {"West entry building", -61, 223},   /*n51*/
    {"Science", 647, 211},   /*n52*/
    {"Medical", 170, 263},   /*n53*/
    {"Building south of Law", 405, 256},   /*n54*/
    {"Small building (hostel girls area, 1)", 249, 313},   /*n55*/
    {"Building (hostel girls area, 2)", 262, 303},   /*n56*/
    {"Hostel (boys) - west building", 349, 309},   /*n57*/
    {"Hostel building (east of it)", 388, 309},   /*n58*/
    {"Canteen (hostel area)", 442, 296},   /*n59*/
    {"Hostel (boys) - south building", 449, 361},   /*n60*/
};

/* Roads between nodes, both ways: {start node, end node, distance in metres} */
static const Edge edges[] = {
    {1, 2, 39.2},    {2, 3, 248.6},   {2, 5, 115.0},   {3, 4, 437.6},
    {3, 10, 91.8},   {6, 7, 52.0},    {7, 8, 100.0},   {7, 14, 101.0},
    {8, 9, 41.0},    {8, 15, 105.0},  {8, 39, 27.0},   {9, 10, 106.1},
    {9, 16, 105.0},  {9, 38, 14.7},   {9, 40, 30.0},   {10, 11, 193.6},
    {10, 17, 114.0}, {10, 38, 92.6},  {11, 12, 243.0}, {11, 18, 133.0},
    {13, 14, 77.2},  {14, 15, 102.8}, {14, 20, 56.0},  {15, 16, 41.0},
    {15, 39, 84.0},  {16, 17, 111.0}, {16, 40, 87.0},  {16, 42, 41.0},
    {17, 23, 79.0},  {17, 42, 78.0},  {18, 19, 143.0}, {18, 24, 73.0},
    {18, 43, 13.0},  {19, 41, 57.0},  {19, 43, 130.0}, {19, 44, 9.0},
    {19, 52, 113.0}, {20, 21, 105.2}, {20, 27, 100.0}, {20, 45, 16.2},
    {20, 46, 17.2},  {20, 47, 100.2}, {21, 22, 40.0},  {21, 28, 100.0},
    {21, 45, 95.0},  {21, 46, 92.0},  {21, 47, 13.0},  {22, 29, 100.0},
    {22, 42, 86.0},  {22, 48, 15.0},  {23, 24, 177.0}, {23, 31, 77.0},
    {23, 49, 10.0},  {23, 50, 14.0},  {24, 35, 77.0},  {24, 49, 173.0},
    {24, 50, 177.0}, {25, 51, 27.0},  {26, 27, 81.0},  {27, 28, 106.0},
    {28, 29, 40.0},  {28, 53, 16.0},  {29, 30, 63.0},  {29, 48, 95.0},
    {29, 53, 24.0},  {30, 31, 47.0},  {30, 55, 58.0},  {30, 56, 45.0},
    {31, 32, 45.0},  {32, 33, 39.0},  {32, 57, 46.0},  {33, 34, 31.0},
    {33, 54, 24.0},  {33, 58, 46.0},  {34, 35, 70.0},  {34, 36, 23.0},
    {34, 54, 21.0},  {35, 37, 156.0}, {36, 59, 25.1},  {36, 60, 102.1},
};
#define NUM_EDGES ((int)(sizeof(edges)/sizeof(edges[0])))

double adj[MAX_NODES+1][MAX_NODES+1];

void build_graph(void)
{
    memset(adj,0,sizeof adj);
    for (int i=0;i<NUM_EDGES;i++) {
        adj[edges[i].u][edges[i].v]=edges[i].w;
        adj[edges[i].v][edges[i].u]=edges[i].w;
    }
}

void dijkstra(int src, double dist[], int prev[])
{
    int done[MAX_NODES+1];

    for (int i=1;i<=MAX_NODES;i++) {
        dist[i]=INF;
        prev[i]=0;
        done[i]=0;
    }
    dist[src] = 0;

    for (int count=1;count<=MAX_NODES;count++) {
        /* unvisited node with the smallest distance */
        int u=0;
        double best=INF;
        for (int i=1;i<=MAX_NODES;i++)
            if (!done[i] && dist[i]<best)
            {
                best=dist[i];u=i;
            }
        if (u==0) break;
        done[u]=1;

        for (int v=1;v<=MAX_NODES;v++) {
            if (adj[u][v]>0 && !done[v] && dist[u]+adj[u][v]<dist[v]) {
                dist[v]=dist[u]+adj[u][v];
                prev[v]=u;
            }
        }
    }
}

void print_path(int src,int dst,const double dist[],const int prev[])
{
    int path[MAX_NODES+1],len=0;

    if (dist[dst]>=INF) {
        printf("\nNo road route between n%d and n%d on this map.\n", src, dst);
        return;
    }
    for (int v=dst;v!=0;v=prev[v]) path[len++]=v;

    printf("\nShortest route from n%d to n%d\n", src, dst);
    for (int i=len-1;i>=0;i--) {
        int v=path[i];
        printf("n%-3d %-52s %7.1f m\n", v, nodes[v].desc, dist[v]);
    }
    printf("Total distance: %.1f m (about %.1f minutes walking)\n",
           dist[dst],dist[dst]/WALK_SPEED/60.0);
}

void list_nodes(void)
{
    printf("\n%-5s %s\n", "Node", "Description");
    for (int i=1;i<=MAX_NODES;i++)
        printf("n%-4d %s\n",i,nodes[i].desc);
    printf("\n");
}

int read_node(const char *prompt)
{
    char buf[64];
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return -1;

    char *p=buf;
    while (isspace((unsigned char)*p)) p++;
    if (*p=='q'||*p=='Q') return -1;
    if (strncmp(p,"list",4)==0) return -2;
    if (*p=='n'||*p=='N') p++;

    char *end;
    long v=strtol(p, &end, 10);
    if (end==p||v<1||v>MAX_NODES) return 0;
    return (int)v;
}

int main(void)
{
    double dist[MAX_NODES + 1];
    int prev[MAX_NODES + 1];

    build_graph();
    printf("Nirma University campus: shortest path (Dijkstra)\n");
    printf("Enter node numbers 1-%d. type 'list' to see all nodes, 'q' to quit.\n\n", MAX_NODES);

    for (;;) {
        int a=read_node("Start node: ");
        if (a==-1) break;
        if (a==-2) { list_nodes(); continue; }
        if (a==0) {
            printf("Invalid node. Use a number from 1 to %d.\n\n", MAX_NODES);
            continue;
        }

        int b=read_node("End node: ");
        if (b==-1) break;
        if (b==-2) { list_nodes(); continue; }
        if (b==0) {
            printf("Invalid node. Use a number from 1 to %d.\n\n", MAX_NODES);
            continue;
        }

        dijkstra(a,dist,prev);
        print_path(a,b,dist,prev);
        printf("\n");
    }
    return 0;
}