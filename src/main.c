#include <stdio.h>
#include "graph.h" // Includes graph structure and function prototypes
#include "missions.h"
#include "interface.h" // Includes graphical interface with raylib
#include <stdbool.h>


int main() {
    Graph g; // Define a new graph structure
    char reachableList[MAX_VERTICES][100];
    char unreachableList[MAX_VERTICES][100];
    int reachableCount = 0;
    int unreachableCount = 0;
    bool visited[MAX_VERTICES];
    int selectedVertexCount = 50; // Default value (50 vertices)

    init_graph(&g); // Initialize this graph with size equal to 0

    //Function to generate a test graph
    generate_test_graph(&g, selectedVertexCount);

    /* Old test graph creation
    // Add vertices of diferent names to the graph
    add_vertex(&g, "Dome 1");
    add_vertex(&g, "Research Station 1");
    add_vertex(&g, "Supply Depot 1");
    add_vertex(&g, "Research Station 2");

    // Add directed eges thus the routes from one vertex to another
    add_edge(&g, 0, 1, 2.5, FUNCTIONAL, 10);
    add_edge(&g, 0, 2, 3.0, DAMAGED, 5);
    add_edge(&g, 0, 3, 2.0, DAMAGED, 10); 
    */

    //Mission 1:
    // Display all routes (with their characteristics) from each vertex
    printf("All routes:\n");
    display_routes(&g);

    // Display reachable and unreachable stations from the main dome.
    printf("\n");
    reachable_and_unreachable_stations(&g, 0, visited, reachableList, &reachableCount, unreachableList, &unreachableCount);

    printf("\n");

    //Mission 2:
    find_supply_zones(&g);
    printf("\n");

    launch_gui(&g); // call my interface with my graph (maybe to modify)

    return 0;
}
