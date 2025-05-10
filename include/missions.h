#ifndef MISSIONS_H
#define MISSIONS_H

#include "graph.h" // Include the graph definitions used in mission functions
#include <stdbool.h>

// Maximum number of drones (equal to the number of stations)
#define MAX_DRONES 50

// Maximum number of allocations that can be tracked
#define MAX_ALLOCATIONS 200

// Array to store the drone schedule for each station
extern int drone_schedule[MAX_VERTICES];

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

typedef struct {
    char targetName[50];     // Name of the dome or station (e.g., "Dome_2")
    Urgency urgency;         // Their urgency (medical, oxygen, food)
    bool isStation;          // Whether it’s a station (true) or a dome (false)
    int totalRobots;         // Total robots allocated to this vertex
} Allocation;

int urgency_compare(const void* a, const void* b);
bool is_depot(const char* name);
bool is_target(const char* name);
bool is_station(const char* name);
int allocate_robots(Graph* g, Allocation* output);



//Mission 6:
void schedule_drone_inspections(const Graph* g);

#endif
