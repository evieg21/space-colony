#include <stdbool.h>
#include "graph.h"

// Missions 1 :
// Depth-First Search (DFS) to explore reachable vertices
void dfs(const Graph* g, int current, bool* visited) {
    visited[current] = true; // Define the current vertex as visited

    // Traverse all adjacent edges that are not destroyed
    for (Edge* e = g->vertices[current].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            // Recursively visit unvisited and accessible neighbors
            dfs(g, e->to, visited); 
        }
    }
}

// Displays all stations reachable from the starting vertex
void reachable_stations(const Graph* g, int start) {
    bool visited[MAX_VERTICES] = { false }; // Keep track of visited vertices
    dfs(g, start, visited);// Run DFS from the starting vertex

    printf("Reachable stations from %s:\n", g->vertices[start].name);
    for (int i = 0; i < g->size; ++i) {
        // List all vertices visited and skip the starting vertex itself
        if (i != start && visited[i]) {
            printf("  - %s\n", g->vertices[i].name);
        }
    }
}

// Displays all stations NOT reachable from the starting vertex
void unreachable_stations(const Graph* g, int start) {
    bool visited[MAX_VERTICES] = { false }; // Keep track of visited vertices
    dfs(g, start, visited); // Run DFS from the starting vertex

    printf("Unreachable stations from %s:\n", g->vertices[start].name);
    for (int i = 0; i < g->size; ++i) {
        // List all vertices not visited (except the start)
        if (i != start && !visited[i]) {
            printf("  - %s\n", g->vertices[i].name);
        }
    }
}
