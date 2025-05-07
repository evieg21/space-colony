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

void update_edge_condition(Graph* g, int from, int to, int condition) {
    for (int i = 0; i < g->num_edges[from]; i++) {
        if (g->edges[from][i].to == to) {
            g->edges[from][i].condition = condition;
            break;
        }
    }

    // If the graph is undirected, also update the reverse edge
    for (int i = 0; i < g->num_edges[to]; i++) {
        if (g->edges[to][i].to == from) {
            g->edges[to][i].condition = condition;
            break;
        }
    }
}

void reroute_on_failure(Graph* g, int from, int to, int target_station) {
    update_edge_condition(g, from, to, DESTROYED);

    float dist[MAX_VERTICES];
    int prev[MAX_VERTICES];

    dijkstra(g, MAIN_DOME_ID, dist, prev);

    if (dist[target_station] == INF) {
        printf("No alternate path to station %d.\n", target_station);
    } else {
        printf("Alternate path to station %d found with cost %.1f:\n", target_station, dist[target_station]);
        print_path(prev, target_station);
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
