#ifndef GRAPH_H 
#define GRAPH_H
#include <stdbool.h>

// Maximum number of vertices (stations, domes, depots) that can be in the graph
#define MAX_VERTICES 100  


// --- Data Structures for Graph ---


// Enumeration representing the condition of a supply route (edge)
typedef enum { 
    FUNCTIONAL,   // The route is fully functional and usable
    DAMAGED,      // The route is partially damaged, but still passable
    DESTROYED     // The route is completely destroyed and not usable
} Condition;

// Enumeration defining the urgency of supplies for drone delivery
typedef enum {
    NO_URGENCY = -1,  // No urgency assigned to the vertex
    medical = 0,      // Highest priority (Medical supplies)
    oxygen  = 1,      // Medium priority (Oxygen supplies)
    food    = 2       // Lowest priority (Food supplies)
} Urgency;

// Structure representing an edge (supply route) between two vertices
typedef struct Edge {
    int to;                    // ID of the destination vertex
    float distance;            // Distance of the route (in hours)
    Condition condition;       // Current condition of the route
    bool isInMST;              // Indicates if this edge is part of the MST (Minimum Spanning Tree)
    int capacity;              // Maximum number of drones/robots per hour
    struct Edge* next;         // Pointer to the next edge (linked list)
} Edge;

// Structure representing a vertex (station, dome, or depot)
typedef struct Vertex {
    int id;                    // Unique identifier for the vertex
    char name[50];             // Name of the vertex (Station, Dome, or Depot)
    Urgency urgency;           // Priority level for drone deliveries
    Edge* edges;               // Linked list of outgoing edges (connected routes)
    float x, y;                // Coordinates for GUI display
} Vertex;

// Structure representing the complete graph (network of stations and routes)
typedef struct Graph {
    int size;                  // Current number of vertices in the graph
    Vertex vertices[MAX_VERTICES];  // Array of vertices in the graph
} Graph;


// --- Function Prototypes for Graph Manipulation ---


// Initializes an empty graph
void init_graph(Graph* g);

// Adds a new vertex (station, dome, or depot) to the graph
void add_vertex(Graph* g, const char* name, Urgency urgency);

// Adds a supply route (edge) between two vertices in the graph
void add_edge(Graph* g, int from, int to, float dist, Condition cond, int capacity);

// Displays all the routes (edges) in the graph with their current condition
void display_routes(const Graph* g);

#endif
