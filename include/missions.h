#ifndef MISSIONS_H
#define MISSIONS_H

#include "graph.h" // Include the graph definitions used in mission functions
#include <stdbool.h>


//Function to generate a test graph
void generate_test_graph(Graph* g, int vertex_count);

//Mission 1 :
// Displays all stations that can be reached from the given starting vertex
// Ignores destroyed routes during traversal
// Displays all stations that cannot be reached from the given starting vertex
// Only functional or damaged routes are considered accessible
void reachable_and_unreachable_stations(const Graph* g, int start, bool* visited, char reachableList[][50], int* reachableCount, char unreachableList[][50], int* unreachableCount);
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

#endif
