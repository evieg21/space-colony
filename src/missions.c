#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>
#include "graph.h"
#include "missions.h"
#include <string.h>

#define INF 1e9

// --- Mission Functions Implementation ---

// Maximum number of drones (corresponding to the number of stations)
#define MAX_DRONES 10

// Array for storing the drone schedule for each station
int drone_schedule[MAX_VERTICES];

// Global variables for drone inspection scheduling
Inspection inspections[MAX_VERTICES][MAX_DRONES];
int inspection_count[MAX_VERTICES];


// --- Test Graph Generation ---

// Generates a test graph with random vertices and edges
void generate_test_graph(Graph* g, int vertex_count) {
    srand(time(NULL));

    // Limit the graph size to the maximum allowed
    if (vertex_count > MAX_VERTICES) {
        vertex_count = MAX_VERTICES;
    }

    // Create the main initial vertices (a dome, a station, and a depot)
    add_vertex(g, "Dome_0", NO_URGENCY);
    add_vertex(g, "Station_0", NO_URGENCY);
    add_vertex(g, "Depot_0", NO_URGENCY);
    
    // Counter for each type of vertex
    int dome_count = 1;
    int station_count = 1;
    int depot_count = 1;

    // Add random vertices with unique names and random urgency
    for (int i = 3; i < vertex_count; ++i) {
        int type = rand() % 3;
        char name[50];
        Urgency urgency;

        if (type == 0) {
            snprintf(name, sizeof(name), "Dome_%d", dome_count++);
            urgency = rand() % 3; // Random urgency: MEDICAL, OXYGEN, FOOD
        } else if (type == 1) {
            snprintf(name, sizeof(name), "Station_%d", station_count++);
            urgency = rand() % 3; // Random urgency: MEDICAL, OXYGEN, FOOD
        } else {
            snprintf(name, sizeof(name), "Depot_%d", depot_count++);
            urgency = NO_URGENCY;
        }

        add_vertex(g, name, urgency);
    }

    // Randomly add edges (supply routes) between vertices
    for (int i = 0; i < vertex_count; ++i) {
        int edges = 1 + rand() % 2;  // Each vertex has 1 or 2 connections
        for (int j = 0; j < edges; ++j) {
            int to = rand() % vertex_count;
            if (to != i) {
                float dist = 1.0f + (rand() % 50) / 10.0f;  // Distance: 1.0 to 6.0 hours
                Condition cond = rand() % 3;  // Random condition: FUNCTIONAL, DAMAGED, DESTROYED
                int cap = 5 + rand() % 16;   // Capacity: 5 to 20 drones/hour
                add_edge(g, i, to, dist, cond, cap);
            }
        }
    }
}


// --- Mission 1: Route Assessment ---

// Performs a Depth-First Search (DFS) to explore reachable vertices
void dfs(const Graph* g, int current, bool* visited) {
    visited[current] = true; // Mark the current vertex as visited

    // Traverse all adjacent edges that are not destroyed
    for (Edge* e = g->vertices[current].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            dfs(g, e->to, visited); // Recursively visit each neighbor
        }
    }
}

// Identifies reachable and unreachable stations starting from a given vertex
void reachable_and_unreachable_stations(const Graph* g, int start, bool* visited, 
                                        char reachableList[][100], int* reachableCount, 
                                        char unreachableList[][100], int* unreachableCount) {
    // Initialize all vertices as not visited
    for (int i = 0; i < g->size; ++i) {
        visited[i] = false;
    }

    // Start the DFS from the starting vertex
    dfs(g, start, visited);

    // Collect reachable and unreachable stations
    *reachableCount = 0;
    *unreachableCount = 0;

    for (int i = 0; i < g->size; ++i) {
        if (i == start) continue;  // Skip the starting vertex

        if (visited[i]) {
            snprintf(reachableList[*reachableCount], 100, "%s", g->vertices[i].name);
            (*reachableCount)++;
        } else {
            snprintf(unreachableList[*unreachableCount], 100, "%s", g->vertices[i].name);
            (*unreachableCount)++;
        }
    }
}


// --- Mission 2: Supply Zone Identification ---

// Depth-First Search (DFS) to identify all vertices in a given supply zone
static void dfs_zone(const Graph* g, int v, bool* visited, int* zone_ids, int zone_id) {
    visited[v] = true;        // Mark the current vertex as visited
    zone_ids[v] = zone_id;    // Assign the current zone ID to the vertex

    // Explore all connected vertices that are not destroyed
    for (Edge* e = g->vertices[v].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            dfs_zone(g, e->to, visited, zone_ids, zone_id);
        }
    }
}

// Identifies and prints all supply zones in the graph
void find_supply_zones(const Graph* g) {
    // Initialize visited array and zone identifiers
    bool visited[MAX_VERTICES] = { false };
    int zone_ids[MAX_VERTICES] = { 0 };
    int zone_id = 1;

    // Explore each unvisited vertex to identify its zone
    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            // Perform DFS to mark all connected vertices as part of the same zone
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;  // Move to the next zone ID
        }
    }

    // Display the identified zones
    printf("=== Supply Zones Identified ===\n");
    for (int z = 1; z < zone_id; ++z) {
        printf("Zone %d:\n", z);
        for (int i = 0; i < g->size; ++i) {
            if (zone_ids[i] == z) {
                printf("  - %s\n", g->vertices[i].name);
            }
        }
    }
}

// Returns the total number of supply zones in the graph
int get_supply_zones(const Graph* g, int zone_ids[]) {
    // Initialize visited array and zone identifiers
    bool visited[MAX_VERTICES] = { false };
    int zone_id = 1;

    // Explore each unvisited vertex to identify its zone
    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;
        }
    }

    return zone_id - 1;  // Return the total number of zones identified
}


// --- Mission 3: Optimal Supply Paths (Dijkstra's Algorithm) ---

// Implements Dijkstra's algorithm to find the shortest paths from a starting vertex
void dijkstra(Graph* g, int start, float dist[], int prev[]) {
    int visited[MAX_VERTICES] = {0};  // Array to track visited vertices

    // Initialize all distances to infinity and previous nodes to -1
    for (int i = 0; i < MAX_VERTICES; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;  // Distance to the starting vertex is 0

    // Main loop of the algorithm (repeats for each vertex)
    for (int count = 0; count < g->size - 1; count++) {
        int u = -1;
        float min = INF;

        // Find the unvisited vertex with the smallest distance
        for (int i = 0; i < g->size; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        // If no vertex is reachable, exit the loop
        if (u == -1) break;
        visited[u] = 1;  // Mark the vertex as visited

        // Explore all adjacent vertices of the current vertex
        Edge* e = g->vertices[u].edges;
        while (e != NULL) {
            int v = e->to;
            if (e->condition != DESTROYED && !visited[v]) {
                float weight = e->distance;
            
                // Apply a penalty for damaged edges (increase the cost)
                if (e->condition == DAMAGED) {
                    weight *= 1.5f;  // You can adjust this penalty factor
                }
            
                float alt = dist[u] + weight;
                // If the new distance is shorter, update the distance and predecessor
                if (alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
            e = e->next;  // Move to the next edge
        }
    }
}

// Updates the condition of a specific edge between two vertices
void update_edge_condition(Graph* g, int from, int to, int condition) {
    // Update the condition for the specified edge (from -> to)
    for (Edge* e = g->vertices[from].edges; e != NULL; e = e->next) {
        if (e->to == to) {
            e->condition = condition;
            break;
        }
    }

    // If the graph is undirected, also update the reverse edge (to -> from)
    for (Edge* e = g->vertices[to].edges; e != NULL; e = e->next) {
        if (e->to == from) {
            e->condition = condition;
            break;
        }
    }
}

// Reroutes the path to a target station if a route is destroyed
void reroute_on_failure(Graph* g, int from, int to, int target_station) {
    // Set the specified route to destroyed
    update_edge_condition(g, from, to, DESTROYED);

    // Initialize distance and predecessor arrays for Dijkstra's algorithm
    float dist[MAX_VERTICES];
    int prev[MAX_VERTICES];

    // Run Dijkstra's algorithm from the starting point (vertex 0)
    dijkstra(g, 0, dist, prev);

    // Check if the target station is still reachable
    if (dist[target_station] == INF) {
        printf("No alternate path to station %d.\n", target_station);
    } else {
        printf("Alternate path to station %d found with cost %.1f:\n", target_station, dist[target_station]);
        print_path(prev, target_station); // Display the alternate path
    }
}

// Finds the vertex ID based on a label prefix (e.g., "Dome", "Station") and number
int find_vertex_by_label(Graph* g, const char* prefix, int number) {
    char expected[64];
    snprintf(expected, sizeof(expected), "%s_%d", prefix, number);

    // Search for the vertex with the matching label
    for (int i = 0; i < g->size; ++i) {
        if (strcmp(g->vertices[i].name, expected) == 0) {
            return i;
        }
    }
    return -1;  // Vertex not found
}

// Recursively prints the path from the source to the target using the predecessor array
void print_path(int prev[], int target) {
    // Base case: reached the starting point
    if (prev[target] == -1) {
        printf("%d ", target);
        return;
    }
    // Recursively print the path
    print_path(prev, prev[target]);
    printf("-> %d ", target);
}


// --- Mission 4: Identify Routes to Shield (MST - Minimum Spanning Tree) ---

// Prim's Algorithm for Minimum Spanning Tree (MST)
void mst_prim(const Graph* g) {
    // Arrays to store the MST information
    int parent[MAX_VERTICES];   // Stores the parent of each vertex in the MST
    float key[MAX_VERTICES];    // Cost to include each vertex in the MST
    bool inMST[MAX_VERTICES];   // Tracks which vertices are already included in the MST

    // Initialization of arrays
    for (int i = 0; i < g->size; ++i) {
        key[i] = INF;           // Set initial cost (distance) to infinity
        inMST[i] = false;       // None of the vertices are in the MST initially
        parent[i] = -1;         // No parent assigned yet
    }

    key[0] = 0; // Start the MST from vertex 0 (Dome_0 or the first vertex)

    // Main loop to construct the MST
    for (int count = 0; count < g->size - 1; ++count) {
        float min = INF;
        int u = -1;

        // Find the vertex with the minimum key value that is not in the MST
        for (int v = 0; v < g->size; ++v) {
            if (!inMST[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        }

        // If no vertex is found, the graph is disconnected
        if (u == -1) break;

        // Include the selected vertex in the MST
        inMST[u] = true;

        // Explore all adjacent vertices of the selected vertex
        for (Edge* e = g->vertices[u].edges; e != NULL; e = e->next) {
            int v = e->to;

            // Only consider vertices not in the MST and non-destroyed routes
            if (!inMST[v] && e->condition != DESTROYED && e->distance < key[v]) {
                key[v] = e->distance;  // Update the distance (cost)
                parent[v] = u;         // Set the parent of the vertex

                // Mark this edge as part of the MST
                e->isInMST = true;

                // Also mark the reverse edge (since the graph is undirected)
                Edge* reverse_edge = g->vertices[v].edges;
                while (reverse_edge != NULL) {
                    if (reverse_edge->to == u) {
                        reverse_edge->isInMST = true;
                        break;
                    }
                    reverse_edge = reverse_edge->next;
                }
            }
        }
    }

    // Display the results of the MST
    printf("\n*** Minimum Spanning Tree (Shielded Routes) ***\n");
    float total = 0.0f;

    // Iterate through all vertices to display the MST routes
    for (int i = 1; i < g->size; ++i) {
        if (parent[i] != -1) {
            // Display the route in the MST
            printf("Route from %s to %s (Cost = %.2f)\n",
                   g->vertices[parent[i]].name,
                   g->vertices[i].name,
                   key[i]);
            total += key[i];  // Sum the cost of all MST routes
        } else {
            // Indicate that the vertex is disconnected
            printf("Vertex %s is disconnected and cannot be shielded.\n", g->vertices[i].name);
        }
    }
    // Display the total cost of the MST
    printf("Total shielding cost: %.2f\n", total);
}


// --- Mission 5: Robot Deliveries and Allocation (Flow Network - Max Flow) ---

// Initialize the flow network graph
void init_flow_graph(FlowGraph* g, int size) {
    g->size = size;
    for (int i = 0; i < size; ++i) {
        g->edge_count[i] = 0;
    }
}

// Add a directed edge to the flow network with a specified capacity
void add_flow_edge(FlowGraph* g, int from, int to, int capacity) {
    // Allocate memory for forward and reverse edges
    FlowEdge* fwd = malloc(sizeof(FlowEdge));
    FlowEdge* rev = malloc(sizeof(FlowEdge));

    // Check for successful memory allocation
    if (!fwd || !rev) {
        fprintf(stderr, "Memory allocation failed for FlowEdge\n");
        exit(EXIT_FAILURE);
    }

    // Initialize the forward and reverse edges
    *fwd = (FlowEdge){.to = to, .rev = g->edge_count[to], .capacity = capacity, .flow = 0};
    *rev = (FlowEdge){.to = from, .rev = g->edge_count[from], .capacity = 0, .flow = 0};

    // Add the edges to the adjacency list
    g->adj[from][g->edge_count[from]++] = fwd;
    g->adj[to][g->edge_count[to]++] = rev;
}

// Depth-First Search (DFS) to find an augmenting path in the flow network
bool flow_dfs(FlowGraph* g, int u, int t, bool* visited, int* parent, int* edgeIdx) {
    visited[u] = true;
    if (u == t) return true; // If target is reached

    // Explore all adjacent edges
    for (int i = 0; i < g->edge_count[u]; ++i) {
        FlowEdge* e = g->adj[u][i];
        // Check for residual capacity and unvisited nodes
        if (!visited[e->to] && e->flow < e->capacity) {
            parent[e->to] = u;
            edgeIdx[e->to] = i;
            if (flow_dfs(g, e->to, t, visited, parent, edgeIdx))
                return true;
        }
    }
    return false;
}

// Ford-Fulkerson algorithm to calculate the maximum flow
int ford_fulkerson(FlowGraph* g, int s, int t) {
    int maxFlow = 0;
    bool visited[MAX_FLOW_VERTICES];
    int parent[MAX_FLOW_VERTICES];
    int edgeIdx[MAX_FLOW_VERTICES];

    // Repeat until no more augmenting paths can be found
    while (true) {
        memset(visited, 0, sizeof(visited));
        if (!flow_dfs(g, s, t, visited, parent, edgeIdx))
            break;

        // Find the minimum capacity on the found path
        int pathFlow = INT_MAX;
        for (int v = t; v != s; v = parent[v]) {
            FlowEdge* e = g->adj[parent[v]][edgeIdx[v]];
            int residual = e->capacity - e->flow;
            if (residual < pathFlow)
                pathFlow = residual;
        }

        // Update the flow values along the path
        for (int v = t; v != s; v = parent[v]) {
            FlowEdge* e = g->adj[parent[v]][edgeIdx[v]];
            FlowEdge* rev = g->adj[e->to][e->rev];
            e->flow += pathFlow;   // Increase flow in forward direction
            rev->flow -= pathFlow; // Decrease flow in reverse direction
        }

        maxFlow += pathFlow; // Accumulate the total flow
    }

    return maxFlow;
}

// Extract the robot allocation based on the flow network results
void parse_flow_to_allocation(FlowGraph* g, Allocation* allocations, int* alloc_count, int source, int sink) {
    *alloc_count = 0;

    // Iterate through all vertices to determine allocated robots
    for (int i = 0; i < g->size; ++i) {
        if (i == source || i == sink) continue;

        int totalFlow = 0;
        // Sum the flow directed to the sink (target)
        for (int j = 0; j < g->edge_count[i]; ++j) {
            FlowEdge* e = g->adj[i][j];
            if (e->to == sink) {
                totalFlow += e->flow;
            }
        }

        // If the station received any robots, store the allocation
        if (totalFlow > 0) {
            strcpy(allocations[*alloc_count].targetName, g->vertices[i].name);
            allocations[*alloc_count].totalRobots = totalFlow;
            allocations[*alloc_count].urgency = g->vertices[i].urgency;
            allocations[*alloc_count].isStation = strstr(g->vertices[i].name, "Station") != NULL;
            (*alloc_count)++;
        }
    }
}

// Allocate robots using a flow network (Ford-Fulkerson method)
void allocate_robots(Graph* g, int* robot_allocation) {
    memset(robot_allocation, 0, sizeof(int) * g->size);

    // Initialize the flow network with source and sink nodes
    FlowGraph flowGraph;
    init_flow_graph(&flowGraph, g->size + 2);
    int source = g->size; // Source node for depots
    int sink = g->size + 1; // Sink node for stations

    // Connect source to all depots with infinite capacity
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            add_flow_edge(&flowGraph, source, i, INF);
        }
    }

    // Connect depots to stations based on route capacities
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL || e->condition == DAMAGED) {
                add_flow_edge(&flowGraph, i, e->to, e->capacity);
            }
        }
    }

    // Connect stations to the sink with capacity based on urgency
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            int priority_capacity = (g->vertices[i].urgency == 0) ? 1000 :
                                    (g->vertices[i].urgency == 1) ? 500 : 
                                    (g->vertices[i].urgency == 2) ? 100 : 0;
            add_flow_edge(&flowGraph, i, sink, priority_capacity);
        }
    }

    // Calculate the maximum flow using Ford-Fulkerson
    int maxFlow = ford_fulkerson(&flowGraph, source, sink);
    printf("Max Robots Delivered (Flow): %d\n", maxFlow);

    // Assign robots to stations based on the flow results
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            int totalRobots = 0;
            for (int j = 0; j < flowGraph.edge_count[i]; ++j) {
                FlowEdge* e = flowGraph.adj[i][j];
                if (e->to == sink) {
                    totalRobots += e->flow;
                }
            }
            robot_allocation[i] = totalRobots;
        }
    }
}


// --- Mission 6: Drone Inspection Scheduling (Graph Coloring + Scheduling) ---

void schedule_drone_inspections(const Graph* g) {
    // Resetting the drone schedule and inspection counts
    memset(drone_schedule, -1, sizeof(int) * g->size);
    memset(inspection_count, 0, sizeof(int) * g->size);

    // Array to keep track of the current time for each drone
    float current_time[MAX_DRONES] = { 0.0f }; // Start time for each drone
    const float MAX_TIME = 24.0f; // Maximum time limit (24 hours)

    // Iterating over all vertices in the graph (stations and domes)
    for (int i = 0; i < g->size; ++i) {
        // Only schedule inspections for stations and domes
        if (strstr(g->vertices[i].name, "Station") || strstr(g->vertices[i].name, "Dome")) {
            
            // Array to mark drones already used by neighboring vertices
            bool used[MAX_DRONES] = { false };

            // Mark drones already assigned to neighboring vertices
            for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
                if (drone_schedule[e->to] != -1) {
                    used[drone_schedule[e->to]] = true;
                }
            }

            // Assign the first available drone (not used by neighbors)
            for (int d = 0; d < MAX_DRONES; ++d) {
                if (!used[d]) {
                    drone_schedule[i] = d;
                    break;
                }
            }

            // If a drone has been assigned
            if (drone_schedule[i] != -1) {
                int drone_id = drone_schedule[i];
                float start_time = current_time[drone_id];
                float end_time = start_time + 1.0f; // Each inspection lasts 1 hour

                // Ensure that the inspection does not exceed the maximum time limit
                if (end_time > MAX_TIME) {
                    printf("Inspection not planned at %s: Exceeds time limit.\n", g->vertices[i].name);
                    continue;
                }

                // Store the inspection schedule
                inspections[i][inspection_count[i]].drone_id = drone_id;
                inspections[i][inspection_count[i]].start_time = start_time;
                inspections[i][inspection_count[i]].end_time = end_time;
                inspection_count[i]++;

                // Advance the drone's current time to the end of the inspection
                current_time[drone_id] = end_time;

                // Display planned inspection in the console
                printf("Inspection planned at %s: Drone %d from %.1f to %.1f\n", 
                       g->vertices[i].name, drone_id, start_time, end_time);
            }
        }
    }
}


// --- BONUS 1: Drone Tour Optimization ---

// Function to check if the graph is Eulerian
bool is_eulerian(Graph* g) {
    int odd_count = 0;

    // Calculate the degree of each vertex and count those with odd degrees
    for (int i = 0; i < g->size; ++i) {
        int degree = 0;
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL) {
                degree++;
            }
        }

        // Count vertices with an odd degree
        if (degree % 2 != 0) {
            odd_count++;
        }
    }

    // A graph is Eulerian if all vertices have an even degree
    return (odd_count == 0);
}

// Function to make the graph Eulerian by adding necessary edges
void make_graph_eulerian(Graph* g) {
    int odd_vertices[MAX_VERTICES];
    int odd_count = 0;

    // Identify vertices with an odd degree
    for (int i = 0; i < g->size; ++i) {
        int degree = 0;
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL) {
                degree++;
            }
        }

        // Store vertices with an odd degree
        if (degree % 2 != 0) {
            odd_vertices[odd_count++] = i;
        }
    }

    // If the graph has an even number of odd vertices, it can be made Eulerian
    for (int i = 0; i < odd_count; i += 2) {
        int v1 = odd_vertices[i];
        int v2 = odd_vertices[i + 1];

        // Add a functional route between the two odd vertices to make them even
        add_edge(g, v1, v2, 1.0f, FUNCTIONAL, 10);
        add_edge(g, v2, v1, 1.0f, FUNCTIONAL, 10);

        printf("Added route to make Eulerian: %s <-> %s\n", 
               g->vertices[v1].name, g->vertices[v2].name);
    }
}

// --- Stack Implementation (for Eulerian Tour Calculation) ---

// Stack structure to store the vertices for the Eulerian tour
Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

// Function to check if the stack is empty
bool is_stack_empty(Stack* stack) {
    return stack->top == NULL;
}

// Function to push a vertex onto the stack
void push(Stack* stack, int vertex) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    newNode->vertex = vertex;
    newNode->next = stack->top;
    stack->top = newNode;
}

// Function to pop a vertex from the stack
int pop(Stack* stack) {
    if (is_stack_empty(stack)) {
        return -1; // Indicator of empty stack
    }

    StackNode* temp = stack->top;
    int vertex = temp->vertex;
    stack->top = temp->next;
    free(temp);
    return vertex;
}

// Function to free all stack memory
void free_stack(Stack* stack) {
    while (!is_stack_empty(stack)) {
        pop(stack);
    }
    free(stack);
}

// --- Function to Calculate the Eulerian Tour (if possible) ---

void eulerian_tour(Graph* g, int start, int* tour, int* tour_size) {
    *tour_size = 0; // Initialize the tour size
    Stack* stack = create_stack();
    push(stack, start);

    // Array to track visited edges (preventing duplicate visits)
    int* visited_edges = (int*)calloc(MAX_VERTICES * MAX_VERTICES, sizeof(int));
    int current;

    // Perform the Eulerian Tour using a stack-based DFS
    while (!is_stack_empty(stack)) {
        current = stack->top->vertex;
        bool found = false;

        // Explore all adjacent functional routes
        for (Edge* e = g->vertices[current].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL && !visited_edges[current * MAX_VERTICES + e->to]) {
                // Mark the edge as visited (both directions for undirected graph)
                visited_edges[current * MAX_VERTICES + e->to] = 1;
                visited_edges[e->to * MAX_VERTICES + current] = 1;
                
                // Continue to the next vertex (DFS)
                push(stack, e->to);
                found = true;
                break;
            }
        }

        // If no more routes, backtrack
        if (!found) {
            tour[*tour_size] = pop(stack);
            (*tour_size)++;
        }
    }

    // Cleanup
    free(visited_edges);
    free_stack(stack);
}