#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

// --- Graph Functions Implementation ---


// Initializes an empty graph with zero vertices
void init_graph(Graph* g) {
    g->size = 0;
}

// Adds a new vertex (station, dome, or depot) to the graph
void add_vertex(Graph* g, const char* name, Urgency urgency) {
    // Prevent adding more vertices if the maximum limit is reached
    if (g->size >= MAX_VERTICES) return;

    // Assign a unique ID to the new vertex
    g->vertices[g->size].id = g->size;

    // Set the name of the vertex (max 50 characters)
    strncpy(g->vertices[g->size].name, name, 50);

    // Initialize the list of edges for this vertex to NULL
    g->vertices[g->size].edges = NULL;

    // Set the urgency level for drone deliveries
    g->vertices[g->size].urgency = urgency; 

    // Increment the total number of vertices in the graph
    g->size++;
}

// Adds a bidirectional edge (route) between two vertices in the graph
void add_edge(Graph* g, int from, int to, float dist, Condition cond, int cap) {
    // Create an edge from vertex 'from' to vertex 'to'
    Edge* e1 = malloc(sizeof(Edge));
    e1->to = to;
    e1->distance = dist;
    e1->condition = cond;
    e1->capacity = cap;
    e1->next = g->vertices[from].edges;
    g->vertices[from].edges = e1;

    // Create a reverse edge from vertex 'to' to vertex 'from' (undirected graph)
    Edge* e2 = malloc(sizeof(Edge));
    e2->to = from;
    e2->distance = dist;
    e2->condition = cond;
    e2->capacity = cap;
    e2->next = g->vertices[to].edges;
    g->vertices[to].edges = e2;
}

// Converts a condition type to its corresponding string representation
const char* condition_to_str(Condition cond) {
    switch (cond) {
        case FUNCTIONAL: return "Functional";
        case DAMAGED: return "Damaged";
        case DESTROYED: return "Destroyed";
        default: return "Unknown";
    }
}

// Displays all routes (edges) in the graph with their properties
void display_routes(const Graph* g) {
    // Iterate over each vertex in the graph
    for (int i = 0; i < g->size; ++i) {
        printf("From %s:\n", g->vertices[i].name);

        // Traverse the list of edges for the current vertex
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            printf("  -> %s (distance: %.2f h, condition: %s, capacity: %d drones/hour)\n",
                g->vertices[e->to].name,      // Destination vertex name
                e->distance,                  // Distance of the route
                condition_to_str(e->condition), // Condition of the route
                e->capacity);                 // Maximum drone capacity
        }
    }
}
