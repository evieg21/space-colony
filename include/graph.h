#ifndef GRAPH_H 
#define GRAPH_H
#include <stdbool.h>

#define MAX_VERTICES 100  // Maximum number of vertices (stations, domes, depots) in the graph

// File of data structures and functions linked to the graph :

// Enum to represent the condition of a supply route
typedef enum { FUNCTIONAL, DAMAGED, DESTROYED } Condition;

// For drone delivery priority
typedef enum {
    NO_URGENCY = -1, //No urgency assigned 
    medical = 0,  // Highest priority
    oxygen  = 1,
    food    = 2   // Lowest priority
} Urgency;

// Structure representing an edge (supply route) in the graph
typedef struct Edge {
    int to;                    // Destination vertex ID
    float distance;            // Distance or travel time in hours
    Condition condition;       // Condition of the route
    bool isInMST;              // Boolean defining connectivity
    int capacity;              // Maximum capacity (robots/drones per hour)
    struct Edge* next;         // Pointer to the next edge (linked list structure)
} Edge;

// Structure representing a vertex (station, dome, or depot)
typedef struct Vertex {
    int id;                    // Unique identifier for the vertex
    char name[50];             // Name of the station or dome
    Urgency urgency;           // Urgency priority for drone deliveries             
    Edge* edges;               // Linked list of outgoing edges (supply routes)
    float x, y;                // Coordinates for GUI positioning
} Vertex;

// Structure representing the full graph
typedef struct Graph {
    int size;                  // Current number of vertices in the graph
    Vertex vertices[MAX_VERTICES];  // Array of vertices
} Graph;

// Function prototypes

// Initialize the graph with zero vertex
void init_graph(Graph* g);

// Add a vertex with a given name to the graph
void add_vertex(Graph* g, const char* name, Urgency urgency);

// Add an edge (supply route) between two vertices
void add_edge(Graph* g, int from, int to, float dist, Condition cond, int capacity);

// Display all routes and their current condition
void display_routes(const Graph* g);

#endif
