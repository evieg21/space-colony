#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "graph.h"

//Function to generate a test graph
const char* random_name_prefix[] = {"Dome", "Station", "Depot"};
#define PREFIX_COUNT 3

void generate_test_graph(Graph* g, int vertex_count) {
    srand(time(NULL));

    // Add of vertices
    for (int i = 0; i < vertex_count; ++i) {
        char name[50];
        snprintf(name, sizeof(name), "%s_%d", random_name_prefix[rand() % PREFIX_COUNT], i);
        add_vertex(g, name);
    }

    // Add of edges
    for (int i = 0; i < vertex_count; ++i) {
        int edges = 2 + rand() % 3;  // 2 to 4 connexions by vertex
        for (int j = 0; j < edges; ++j) {
            int to = rand() % vertex_count;
            if (to != i) {
                float dist = 1.0f + (rand() % 50) / 10.0f;  // 1.0 à 6.0 h
                Condition cond = rand() % 3;  // FUNCTIONAL, DAMAGED, DESTROYED
                int cap = 5 + rand() % 16;   // 5 to 20 drones/h
                add_edge(g, i, to, dist, cond, cap);
            }
        }
    }
}

// Missions 1 : Route Assessment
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
