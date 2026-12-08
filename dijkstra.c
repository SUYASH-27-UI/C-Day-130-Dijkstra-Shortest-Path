
#include <stdio.h>
#include <limits.h>

#define MAX 20
#define INF (LLONG_MAX / 4)

int graph[MAX][MAX];

void dijkstra(int n, int source, int destination) {
    long long distance[MAX];
    int visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < n; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[source] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || distance[i] < distance[u])) {
                u = i;
            }
        }

        if (u == -1 || distance[u] == INF)
            break;

        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] > 0) {
                long long newDistance =
                    distance[u] + graph[u][v];

                if (newDistance < distance[v]) {
                    distance[v] = newDistance;
                    parent[v] = u;
                }
            }
        }
    }

    printf("\n===== SHORTEST PATH RESULT =====\n");

    if (distance[destination] == INF) {
        printf("Destination is unreachable!\n");
        return;
    }

    printf("Shortest Distance: %lld\n",
           distance[destination]);

    int path[MAX];
    int count = 0;

    for (int current = destination;
         current != -1;
         current = parent[current]) {

        path[count++] = current;
    }

    printf("Shortest Path: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%d", path[i] + 1);

        if (i > 0)
            printf(" -> ");
    }

    printf("\n");
}

int main() {
    int n, edges;
    int source, destination;

    printf("Enter number of locations: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid number of locations!\n");
        return 1;
    }

    printf("Enter number of roads: ");
    if (scanf("%d", &edges) != 1 ||
        edges < 0 || edges > n * (n - 1) / 2) {
        printf("Invalid number of roads!\n");
        return 1;
    }

    for (int i = 0; i < edges; i++) {
        int u, v, weight;

        printf("Enter location1 location2 distance: ");

        if (scanf("%d %d %d", &u, &v, &weight) != 3 ||
            u < 1 || u > n ||
            v < 1 || v > n ||
            u == v || weight <= 0) {

            printf("Invalid road details!\n");
            return 1;
        }

        graph[u - 1][v - 1] = weight;
        graph[v - 1][u - 1] = weight;
    }

    printf("Enter source location: ");
    if (scanf("%d", &source) != 1 ||
        source < 1 || source > n) {
        printf("Invalid source!\n");
        return 1;
    }

    printf("Enter destination location: ");
    if (scanf("%d", &destination) != 1 ||
        destination < 1 || destination > n) {
        printf("Invalid destination!\n");
        return 1;
    }

    dijkstra(n, source - 1, destination - 1);

    return 0;
}
