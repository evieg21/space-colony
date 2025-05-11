#include <stdio.h>
#include "graph.h"     // Includes graph structure and function prototypes
#include "missions.h"  // Includes mission functions (reachability, supply zones, etc.)
#include "interface.h" // Includes graphical interface with Raylib
#include <stdbool.h>


int main() {
    
    // Create a new graph structure
    Graph g;

    // Arrays to store the names of reachable and unreachable stations
    char reachableList[MAX_VERTICES][100];
    char unreachableList[MAX_VERTICES][100];
    int reachableCount = 0;    // Counter for reachable stations
    int unreachableCount = 0;  // Counter for unreachable stations
    bool visited[MAX_VERTICES]; // Array to track visited vertices (for DFS)
    
    // Define the default number of vertices (50 by default)
    int selectedVertexCount = 50;

    // Initialize the graph with zero vertices
    init_graph(&g);

    // Generate a test graph with the specified number of vertices
    generate_test_graph(&g, selectedVertexCount);

    // Mission 1:
    // Display all routes and their characteristics (condition, capacity)
    printf("All routes:\n");
    display_routes(&g);

    // Display reachable and unreachable stations from the main dome.
    printf("\n");
    reachable_and_unreachable_stations(&g, 0, visited, reachableList, &reachableCount, unreachableList, &unreachableCount);

    // Display the list of reachable stations
    printf("\nReachable Stations:\n");
    for (int i = 0; i < reachableCount; i++) {
        printf(" - %s\n", reachableList[i]);
    }

    // Display the list of unreachable stations
    printf("\nUnreachable Stations:\n");
    for (int i = 0; i < unreachableCount; i++) {
        printf(" - %s\n", unreachableList[i]);
    }

    //Mission 2: 
    //Display Detected Supply Zones
    find_supply_zones(&g);
    printf("\n");

    // --- Launch the Graphical User Interface (GUI) ---
    // Display the graph and allow user interaction via the GUI
    launch_gui(&g); // call my interface with my graph (maybe to modify)
    
    // End of the program
    return 0;
}
