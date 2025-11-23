#include <stdio.h>

#define MAX 10

int adj[MAX][MAX], visited[MAX], parent[MAX];
int queue[MAX], front = 0, rear = 0;

void enqueue(int v) { queue[rear++] = v; }
int dequeue() { return queue[front++]; }

int main() {
    int n, m, i, u, v, src;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    // Initialize adjacency matrix
    for (i = 1; i <= n; i++)
        for (v = 1; v <= n; v++)
            adj[i][v] = 0;

    printf("Enter number of links: ");
    scanf("%d", &m);

    printf("Enter %d edges (u v):\n", m);
    for (i = 0; i < m; i++) {
        scanf("%d %d", &u, &v);
        adj[u][v] = adj[v][u] = 1; // undirected graph
    }

    printf("Enter source node: ");
    scanf("%d", &src);

    visited[src] = 1;
    parent[src] = 0;
    enqueue(src);

    printf("\nBFS Order: ");
    while (front < rear) {
        u = dequeue();
        printf("%d ", u);
        for (v = 1; v <= n; v++) {
            if (adj[u][v] && !visited[v]) {
                visited[v] = 1;
                parent[v] = u;
                enqueue(v);
            }
        }
    }

    printf("\n\nBroadcast Tree (Parent -> Child):\n");
    for (i = 1; i <= n; i++) {
        if (i != src && parent[i])
            printf("%d -> %d\n", parent[i], i);
    }

    return 0;
}
