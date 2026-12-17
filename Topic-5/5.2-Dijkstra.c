#include <stdio.h>
#define MAX 20
#define INF 9999

int main() {
    int n, cost[MAX][MAX], dist[MAX], visited[MAX];
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter cost matrix (0 if no edge, use 9999 for INF):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &cost[i][j]);

    int src;
    printf("Enter source (0-%d): ", n - 1);
    scanf("%d", &src);

    for (int i = 0; i < n; i++) {
        dist[i] = cost[src][i];
        visited[i] = 0;
    }
    dist[src] = 0;
    visited[src] = 1;

    for (int count = 1; count < n; count++) {
        int min = INF, u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && dist[i] < min) {
                min = dist[i]; u = i;
            }
        if (u == -1) break;
        visited[u] = 1;
        for (int v = 0; v < n; v++) {
            if (!visited[v] && cost[u][v] != 0 && dist[u] + cost[u][v] < dist[v])
                dist[v] = dist[u] + cost[u][v];
        }
    }

    printf("Vertex  Distance from %d\n", src);
    for (int i = 0; i < n; i++)
        printf("%d       %d\n", i, dist[i]);
    return 0;
}
