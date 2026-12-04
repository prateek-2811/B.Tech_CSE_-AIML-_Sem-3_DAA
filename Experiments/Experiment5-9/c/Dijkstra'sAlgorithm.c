#include <stdio.h>
#include <limits.h>

#define MAX 100

int main() {
int n, i, j, source;
int graph[MAX][MAX];
int dist[MAX], visited[MAX] = {0};

printf("Enter the number of vertices: ");
scanf("%d", &n);

if (n < 1 || n > MAX) {
    printf("Number of vertices must be between 1 and %d.\n", MAX);
    return 1;
}

printf("\nEnter the adjacency matrix row by row.\n");
printf("Enter 0 if there is no edge between two vertices.\n");
printf("All edge weights must be non-negative.\n\n");

for (i = 0; i < n; i++) {
    for (j = 0; j < n; j++) {
        printf("Enter weight from vertex %d to vertex %d: ", i, j);
        scanf("%d", &graph[i][j]);

        if (graph[i][j] < 0) {
            printf("Negative weights are not allowed in Dijkstra's algorithm.\n");
            return 1;
        }
    }
}

printf("\nEnter the source vertex (0 to %d): ", n - 1);
scanf("%d", &source);

if (source < 0 || source >= n) {
    printf("Invalid source vertex.\n");
    return 1;
}

for (i = 0; i < n; i++) {
    dist[i] = INT_MAX;
}

dist[source] = 0;

for (i = 0; i < n; i++) {
    int u = -1;

    for (j = 0; j < n; j++) {
        if (!visited[j] &&
            (u == -1 || dist[j] < dist[u])) {
            u = j;
        }
    }

    if (u == -1 || dist[u] == INT_MAX) {
        break;
    }

    visited[u] = 1;

    for (j = 0; j < n; j++) {
        if (!visited[j] && graph[u][j] > 0 &&
            dist[u] <= INT_MAX - graph[u][j] &&
            dist[u] + graph[u][j] < dist[j]) {
            dist[j] = dist[u] + graph[u][j];
        }
    }
}

printf("\nShortest distances from source vertex %d:\n", source);

for (i = 0; i < n; i++) {
    if (dist[i] == INT_MAX) {
        printf("Vertex %d: Unreachable\n", i);
    } else {
        printf("Vertex %d: %d\n", i, dist[i]);
    }
}

return 0;

}
