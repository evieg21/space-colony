#ifndef MISSIONS_H
#define MISSIONS_H

#include "graph.h" // Include the graph definitions used in mission functions
#include <stdbool.h>

// Maximum number of drones (equal to the number of stations)
#define MAX_DRONES 10

// Maximum number of allocations that can be tracked
#define MAX_ALLOCATIONS 200

// Array to store the drone schedule for each station
extern int drone_schedule[MAX_VERTICES];

#define MAX_FLOW_VERTICES 200  // Upper limit of flow network vertices

#define MAX_EDGES 40 //For each vertices in mission 5

//Function to generate a test graph
void generate_test_graph(Graph* g, int vertex_count);

//Mission 1 :
// Displays all stations that can be reached from the given starting vertex
// Ignores destroyed routes during traversal
// Displays all stations that cannot be reached from the given starting vertex
// Only functional or damaged routes are considered accessible
void reachable_and_unreachable_stations(const Graph* g, int start, bool* visited, char reachableList[][100], int* reachableCount, char unreachableList[][100], int* unreachableCount);
const char* condition_to_str(Condition cond);

//Mission 2 :
void find_supply_zones(const Graph* g);
int get_supply_zones(const Graph* g, int zone_ids[]);


//Mission 3 :
void dijkstra(Graph* g, int start, float dist[], int prev[]) ;
int find_vertex_by_label(Graph* g, const char* prefix, int number);
void print_path(int prev[], int target);

//Mission 4:
void mst_prim(const Graph* g);

//Mission 5:


typedef struct FlowEdge {
    int to, rev;
    int capacity, flow;
} FlowEdge;


typedef struct {
    int urgency;
    char name[50];
    float x, y;  
} FlowVertexInfo;

typedef struct FlowGraph {
    int size;
    int edge_count[MAX_VERTICES];
    FlowEdge* adj[MAX_VERTICES][MAX_EDGES];  // Adjacency list for each vertex
    FlowVertexInfo vertices[MAX_VERTICES];   // Per-vertex metadata (urgency, name, etc.)
} FlowGraph;



typedef struct Allocation {
    char targetName[50];
    int totalRobots;
    int urgency;
    bool isStation;
} Allocation;

void allocate_robots(Graph* g, int* robot_allocation);


void init_flow_graph(FlowGraph* g, int size);
void add_flow_edge(FlowGraph* g, int from, int to, int capacity);
bool flow_dfs(FlowGraph* g, int u, int t, bool* visited, int* parent, int* edgeIdx);
int ford_fulkerson(FlowGraph* g, int s, int t);
void parse_flow_to_allocation(FlowGraph* g, Allocation* allocations, int* alloc_count, int source, int sink);

//Mission 6:
// Structure pour stocker les informations de planification d'inspection
typedef struct {
    int drone_id;       // ID du drone
    float start_time;   // Heure de début de l'inspection
    float end_time;     // Heure de fin de l'inspection
} Inspection;

// Tableau des inspections pour chaque station
extern Inspection inspections[MAX_VERTICES][MAX_DRONES];
extern int inspection_count[MAX_VERTICES]; // Nombre d'inspections par station

void schedule_drone_inspections(const Graph* g);

//BONUS 1:
bool is_eulerian(Graph* g);
void make_graph_eulerian(Graph* g);

// Structure de la pile (Stack) pour le parcours eulérien
typedef struct StackNode {
    int vertex;
    struct StackNode* next;
} StackNode;

typedef struct {
    StackNode* top;
} Stack;

// Prototypes des fonctions de la pile (Stack)
Stack* create_stack();
bool is_stack_empty(Stack* stack);
void push(Stack* stack, int vertex);
int pop(Stack* stack);
void free_stack(Stack* stack);


void eulerian_tour(Graph* g, int start, int* tour, int* tour_size);



#endif
