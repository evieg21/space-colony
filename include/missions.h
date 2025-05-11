#ifndef MISSIONS_H
#define MISSIONS_H

#include "graph.h" // Include the graph definitions used in mission functions
#include <stdbool.h>

// ==============================
// Constants and Definitions
// ==============================

// Maximum number of drones (equal to the number of stations)
#define MAX_DRONES 10

// Maximum number of allocations that can be tracked (for robot deliveries)
#define MAX_ALLOCATIONS 200

// Maximum number of vertices in the flow network (for mission 5)
#define MAX_FLOW_VERTICES 200  

// Maximum number of edges for each vertex (mission 5)
#define MAX_EDGES 40 

// ==============================
// Global Variables
// ==============================

// Array to store the drone schedule for each station (mission 6)
extern int drone_schedule[MAX_VERTICES];

// ===================================
// Function Prototypes and Structures
// ===================================


// --- Function to generate a test graph ---
void generate_test_graph(Graph* g, int vertex_count);

// --- Mission 1: Route Assessment ---
// Determines reachable and unreachable stations from a starting point
// Takes into account only functional or damaged routes
void reachable_and_unreachable_stations(const Graph* g, int start, bool* visited, 
                                        char reachableList[][100], int* reachableCount, 
                                        char unreachableList[][100], int* unreachableCount);

// Converts route condition to its string representation (e.g., "Functional", "Damaged")
const char* condition_to_str(Condition cond);


// --- Mission 2: Supply Zone Identification ---
// Identifies and displays the supply zones in the network
void find_supply_zones(const Graph* g);

// Returns the supply zone IDs for each vertex in the graph
int get_supply_zones(const Graph* g, int zone_ids[]);


// --- Mission 3: Optimal Supply Paths (Dijkstra's Algorithm) ---
// Calculates the shortest path from a starting vertex to all other vertices
void dijkstra(Graph* g, int start, float dist[], int prev[]);

// Finds a vertex by its label (prefix and number)
int find_vertex_by_label(Graph* g, const char* prefix, int number);

// Prints the calculated path (from Dijkstra)
void print_path(int prev[], int target);


// --- Mission 4: Shielded Routes (Minimum Spanning Tree) ---
// Constructs a minimum spanning tree (MST) for the network to ensure connectivity
void mst_prim(const Graph* g);


// --- Mission 5: Robot Deliveries and Allocation (Flow Network) ---
// Structure representing an edge in the flow network
typedef struct FlowEdge {
    int to, rev;          // Destination vertex and reverse edge index
    int capacity, flow;   // Maximum capacity and current flow
} FlowEdge;

// Structure representing vertex information in the flow network
typedef struct {
    int urgency;          // Priority for delivery (medical, oxygen, food)
    char name[50];        // Name of the vertex
    float x, y;           // Position for graphical display
} FlowVertexInfo;

// Structure representing the flow network graph
typedef struct FlowGraph {
    int size;                                      // Number of vertices in the flow network
    int edge_count[MAX_VERTICES];                  // Number of edges for each vertex
    FlowEdge* adj[MAX_VERTICES][MAX_EDGES];        // Adjacency list for edges
    FlowVertexInfo vertices[MAX_VERTICES];         // Metadata for each vertex
} FlowGraph;

// Structure for tracking robot allocations (destination and urgency)
typedef struct Allocation {
    char targetName[50];   // Name of the target station or dome
    int totalRobots;       // Number of robots allocated
    int urgency;           // Urgency of the delivery
    bool isStation;        // Indicator if the target is a station
} Allocation;

// Initializes the flow network graph for robot deliveries
void init_flow_graph(FlowGraph* g, int size);

// Adds an edge (route) to the flow network with specified capacity
void add_flow_edge(FlowGraph* g, int from, int to, int capacity);

// Performs Depth-First Search (DFS) in the flow network for max flow calculation
bool flow_dfs(FlowGraph* g, int u, int t, bool* visited, int* parent, int* edgeIdx);

// Computes the maximum flow in the flow network using Ford-Fulkerson algorithm
int ford_fulkerson(FlowGraph* g, int s, int t);

// Parses the flow network results to determine robot allocations to stations
void parse_flow_to_allocation(FlowGraph* g, Allocation* allocations, int* alloc_count, int source, int sink);

// Allocates robots to stations based on the flow network analysis
void allocate_robots(Graph* g, int* robot_allocation);


// --- Mission 6: Drone Inspection Scheduling ---
// Structure to store inspection scheduling details
typedef struct {
    int drone_id;       // ID of the assigned drone
    float start_time;   // Start time of the inspection
    float end_time;     // End time of the inspection
} Inspection;

// Array to store inspection details for each station
extern Inspection inspections[MAX_VERTICES][MAX_DRONES];
extern int inspection_count[MAX_VERTICES]; // Number of inspections per station

// Schedules drone inspections for all stations and domes
void schedule_drone_inspections(const Graph* g);


// ==================================================
// BONUS 1: Drone Tour Optimization (Eulerian Tour)
// ==================================================

// Determines if the graph is Eulerian (all vertices have even degrees)
bool is_eulerian(Graph* g);

// Modifies the graph to make it Eulerian by adding necessary edges
void make_graph_eulerian(Graph* g);

// --- Stack Structure for Eulerian Tour Calculation ---
// Structure for a node in the stack
typedef struct StackNode {
    int vertex;               // Vertex ID
    struct StackNode* next;   // Pointer to the next node
} StackNode;

// Structure for the stack (LIFO)
typedef struct {
    StackNode* top; // Pointer to the top of the stack
} Stack;

// Stack Operations (Push, Pop, Free)
Stack* create_stack();                 // Creates an empty stack
bool is_stack_empty(Stack* stack);     // Checks if the stack is empty
void push(Stack* stack, int vertex);   // Pushes a vertex onto the stack
int pop(Stack* stack);                 // Pops a vertex from the stack
void free_stack(Stack* stack);         // Frees all stack memory

// Calculates an Eulerian tour (if possible) starting from a given vertex
void eulerian_tour(Graph* g, int start, int* tour, int* tour_size);

#endif
