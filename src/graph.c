#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

// File of functions implementation linked to the graph

// Function to initialize the graph with size of zero vertex
void init_graph(Graph* g) {
    g->size = 0;
}

// Function to add a new vertex to the graph
void add_vertex(Graph* g, const char* name, Urgency urgency) {

    // Avoid adding more vertices if the maximum defined is reached
    if (g->size >= MAX_VERTICES) return;

    // Set the ID of the new vertex according to the size
    g->vertices[g->size].id = g->size;

    // Copy the name of the vertex with max of 50 characters
    strncpy(g->vertices[g->size].name, name, 50);

    // Initialize to NULL the edge list for this vertexx
    g->vertices[g->size].edges = NULL;

     // Set urgency
    g->vertices[g->size].urgency = urgency; 

    // Increment the graph size
    g->size++;
}


// Function to add a directed edge from a vertex to an other vertex
void add_edge(Graph* g, int from, int to, float dist, Condition cond, int cap) {
    // Allocate memory for the new edge (A -> B)
    Edge* e1 = malloc(sizeof(Edge));
    e1->to = to;
    e1->distance = dist;
    e1->condition = cond;
    e1->capacity = cap;
    e1->next = g->vertices[from].edges;
    g->vertices[from].edges = e1;

    // Allocate memory for the reverse edge (B -> A)
    Edge* e2 = malloc(sizeof(Edge));
    e2->to = from;
    e2->distance = dist;
    e2->condition = cond;
    e2->capacity = cap;
    e2->next = g->vertices[to].edges;
    g->vertices[to].edges = e2;
}

// Function to convert type condition into their string type equivalent
const char* condition_to_str(Condition cond) {
    switch (cond) {
        case FUNCTIONAL: return "Functional";
        case DAMAGED: return "Damaged";
        case DESTROYED: return "Destroyed";
        default: return "Unknown";
    }
}

// Displays all routes (edges) in the graph along with their properties
void display_routes(const Graph* g) {
    // Iterate through each vertex
    for (int i = 0; i < g->size; ++i) {
        printf("From %s:\n", g->vertices[i].name);

        //Iterate through all edges of the current vertex
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            printf("  -> %s (distance: %.2f h, condition: %s, capacity: %d drones/hour)\n",
                g->vertices[e->to].name, e->distance, condition_to_str(e->condition), e->capacity);
        }
    }
}
