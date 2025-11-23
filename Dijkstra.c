#include <stdio.h>
#define INF 9999   // infinity
#define V 10       // maximum number of vertices (can change as needed)

// Function to find the vertex with minimum distance not yet visited
int minDistance(int dist[], int visited[], int n) {
    int min = INF, min_index = -1;

    for (int v = 0; v < n; v++) {
        if (visited[v] == 0 && dist[v] < min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Dijkstra’s algorithm
void dijkstra(int graph[V][V], int n, int src) {
    int dist[V], visited[V];

    // Step 1: Initialize
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
    }
    dist[src] = 0;

    // Step 2: Loop to find shortest paths
    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);
        visited[u] = 1;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Step 3: Print results
    printf("\nShortest distances from vertex %d:\n", src);
    for (int i = 0; i < n; i++) {
        printf("%d → %d = %d %d\n", src, i, dist[i],i+1);
    }
}

int main() {
    int n, graph[V][V], src;

    // Step 1: Input number of vertices
    printf("Enter number of vertices: ");
    scanf("%d", &n);

    // Step 2: Input adjacency matrix
    printf("\nEnter the adjacency matrix (enter 0 if no edge):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &graph[i][j]);
        }
    }

    // Step 3: Input source vertex
    printf("\nEnter the source vertex (0 to %d): ", n - 1);
    scanf("%d", &src);

    // Step 4: Run Dijkstra
    dijkstra(graph, n, src);

    return 0;
}