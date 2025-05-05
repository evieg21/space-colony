#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "graph.h"
#include "missions.h"
#include <string.h>
#include <limits.h>


#define INF 1e9
#define INF2 INT_MAX

//Function to generate a test graph
const char* random_name_prefix[] = {"Dome", "Station", "Depot"};
#define PREFIX_COUNT 3

void generate_test_graph(Graph* g, int vertex_count) {
    srand(time(NULL));

    // Create the main vertices
    add_vertex(g, "Dome_0");
    add_vertex(g, "Station_0");
    add_vertex(g, "Depot_0");
    
    // counter 
    int dome_count = 1;
    int station_count = 1;
    int depot_count = 1;

    // Add of other vertices randomly named
    for (int i = 3; i < vertex_count; ++i) {
        int type = rand() % 3;
        char name[50];

        if (type == 0) {
            snprintf(name, sizeof(name), "Dome_%d", dome_count++);
        } else if (type == 1) {
            snprintf(name, sizeof(name), "Station_%d", station_count++);
        } else {
            snprintf(name, sizeof(name), "Depot_%d", depot_count++);
        }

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

// Mission 2 : Supply Zone Identification
static void dfs_zone(const Graph* g, int v, bool* visited, int* zone_ids, int zone_id) {
    visited[v] = true;
    zone_ids[v] = zone_id;

    for (Edge* e = g->vertices[v].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            dfs_zone(g, e->to, visited, zone_ids, zone_id);
        }
    }
}

void find_supply_zones(const Graph* g) {
    bool visited[MAX_VERTICES] = { false };
    int zone_ids[MAX_VERTICES] = { 0 };
    int zone_id = 1;

    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;
        }
    }

    printf("=== Supply Zones Identified ===\n");
    for (int z = 1; z < zone_id; ++z) {
        printf("Zone %d:\n", z);
        for (int i = 0; i < g->size; ++i) {
            if (zone_ids[i] == z) {
                printf("  - %s\n", g->vertices[i].name);
            }
        }
    }
}

int get_supply_zones(const Graph* g, int zone_ids[]) {
    bool visited[MAX_VERTICES] = { false };
    int zone_id = 1;

    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;
        }
    }

    return zone_id - 1;  // total number of zones
}

// Mission 3 : Optimal Supply Paths
void dijkstra(Graph* g, int start, float dist[], int prev[]) {
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < g->size; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;

    for (int count = 0; count < g->size - 1; count++) {
        int u = -1;§/
        float min = INF;

        // Find the unvisited vertex with the smallest distance
        for (int i = 0; i < g->size; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1) break; // No more reachable nodes
        visited[u] = 1;

        // Traverse all neighbors of vertex u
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
    for (Edge* e = g->vertices[from].edges; e != NULL; e = e->next) {
        if (e->to == to) {
            e->condition = condition;
            break;
        }
    }

    // If the graph is undirected, also update the reverse edge
    for (Edge* e = g->vertices[to].edges; e != NULL; e = e->next) {
        if (e->to == from) {
            e->condition = condition;
            break;
        }
    }
}

void reroute_on_failure(Graph* g, int from, int to, int target_station) {
    update_edge_condition(g, from, to, DESTROYED);

    float dist[MAX_VERTICES];
    int prev[MAX_VERTICES];

    dijkstra(g, 0, dist, prev);

    if (dist[target_station] == INF) {
        printf("No alternate path to station %d.\n", target_station);
    } else {
        printf("Alternate path to station %d found with cost %.1f:\n", target_station, dist[target_station]);
        print_path(prev, target_station);
    }
}

int find_vertex_by_label(Graph* g, const char* prefix, int number) {
    char expected[64];
    snprintf(expected, sizeof(expected), "%s_%d", prefix, number);

    for (int i = 0; i < g->size; ++i) {
        if (strcmp(g->vertices[i].name, expected) == 0) {
            return i;
        }
    }
    return -1;  // Not found
}

void print_path(int prev[], int target) {
    if (prev[target] == -1) {
        printf("%d ", target);
        return;
    }
    print_path(prev, prev[target]);
    printf("-> %d ", target);
}

//Mission 4

void mst_prim(const Graph* g) {
    int parent[MAX_VERTICES];  // Stores MST
    int key[MAX_VERTICES];     // Cost of including vertex in MST
    bool inMST[MAX_VERTICES];  // Whether vertex is in MST

    for (int i = 0; i < g->size; i++) {
        key[i] = INF2;
        inMST[i] = false;
    }

    key[0] = 0;      // Start from vertex 0
    parent[0] = -1;  // Root has no parent

    for (int count = 0; count < g->size - 1; count++) {
        int min = INF, u = -1;

        // Pick the min key vertex not yet included in MST
        for (int v = 0; v < g->size; v++) {
            if (!inMST[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true;

        // Update adjacent vertices of u
        Edge* e = g->vertices[u].edges;
        while (e != NULL) {
            int v = e->to;
            if (!inMST[v] && e->distance < key[v]) {
                key[v] = e->distance;
                parent[v] = u;
            }
            e = e->next;
        }
    }

    printf("\n*** Minimum Spanning Tree (Shielded Routes) ***\n");
    float total = 0;
    for (int i = 1; i < g->size; i++) {
        printf("Route from %s to %s (Cost = %.2f)\n",
            g->vertices[parent[i]].name,
            g->vertices[i].name,
            key[i]);
        total += key[i];
    }
    printf("Total shielding cost: %.2f\n", total);
}