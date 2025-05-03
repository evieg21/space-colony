#define INF 1e9
#include "graph.h"

void dijkstra(Graph* g, int start, float dist[], int prev[]) {
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < MAX_VERTICES; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;

    for (int count = 0; count < g->size - 1; count++) {
        int u = -1;
        float min = INF;

        for (int i = 0; i < g->size; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1) break; // No more reachable nodes
        visited[u] = 1;

        Edge* e = g->vertices[u].edges;
        while (e != NULL) {
            int v = e->to;
            if (e->condition != DESTROYED && !visited[v]) {
                float alt = dist[u] + e->distance;
                if (alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
            e = e->next;
        }
    }
}

void print_path(int prev[], int target) {
    if (prev[target] == -1) {
        printf("%d ", target);
        return;
    }
    print_path(prev, prev[target]);
    printf("-> %d ", target);
}
