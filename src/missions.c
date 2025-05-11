#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <time.h>
#include "graph.h"
#include "missions.h"
#include <string.h>

#define INF 1e9

// Maximum number of drones (corresponding to the number of stations)
#define MAX_DRONES 10


// Drones used for the inspection of each station
int drone_schedule[MAX_VERTICES];

// Initialisation des variables globales (une seule fois ici)
Inspection inspections[MAX_VERTICES][MAX_DRONES];
int inspection_count[MAX_VERTICES];


//Function to generate a test graph
const char* random_name_prefix[] = {"Dome", "Station", "Depot"};
#define PREFIX_COUNT 3
void generate_test_graph(Graph* g, int vertex_count) {
    srand(time(NULL));

    if (vertex_count > MAX_VERTICES) {
        vertex_count = MAX_VERTICES; // Limits at 100 vertices
    }

    // Create the main vertices
    add_vertex(g, "Dome_0", NO_URGENCY);
    add_vertex(g, "Station_0", NO_URGENCY);
    add_vertex(g, "Depot_0",  NO_URGENCY);
    
    // counter 
    int dome_count = 1;
    int station_count = 1;
    int depot_count = 1;

    // Add of other vertices randomly named
   for (int i = 3; i < vertex_count; ++i) {
    int type = rand() % 3;
    char name[50];
    Urgency urgency;

    if (type == 0) {
        snprintf(name, sizeof(name), "Dome_%d", dome_count++);
        urgency = rand() % 3; // MEDICAL = 0, OXYGEN = 1, FOOD = 2
    } else if (type == 1) {
        snprintf(name, sizeof(name), "Station_%d", station_count++);
        urgency = rand() % 3; // MEDICAL = 0, OXYGEN = 1, FOOD = 2
    } else {
        snprintf(name, sizeof(name), "Depot_%d", depot_count++);
        urgency = NO_URGENCY;
        urgency = NO_URGENCY; 
    }

    add_vertex(g, name, urgency);
}

    // Add of edges
    for (int i = 0; i < vertex_count; ++i) {
        int edges = 1 + rand() % 2;  // 1 or 2 connexions per vertex
        for (int j = 0; j < edges; ++j) {
            int to = rand() % vertex_count;
            if (to != i) {
                float dist = 1.0f + (rand() % 50) / 10.0f;  // 1.0 à 6.0 h
                Condition cond = rand() % 3;  // FUNCTIONAL, DAMAGED, DESTROYED
                int cap = 5 + rand() % 16;   // 5 to 20 drones/h
                add_edge(g, i, to, dist, cond, cap);
            }
        }
    }
}

// Missions 1 : Route Assessment
// Depth-First Search (DFS) to explore reachable vertices
void dfs(const Graph* g, int current, bool* visited) {
    visited[current] = true; // Define the current vertex as visited

    // Traverse all adjacent edges that are not destroyed
    for (Edge* e = g->vertices[current].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            // Recursively visit unvisited and accessible neighbors
            dfs(g, e->to, visited); 
        }
    }
}

// Collect reachable and unreachable stations from Dome_0
void reachable_and_unreachable_stations(const Graph* g, int start, bool* visited, char reachableList[][100], int* reachableCount, char unreachableList[][100], int* unreachableCount) {
    // Initialize all vertices as not visited
    for (int i = 0; i < g->size; ++i) {
        visited[i] = false;
    }

    // Start the DFS (Depth-First Search)
    dfs(g, start, visited);

    // Collect reachable and unreachable stations
    *reachableCount = 0;
    *unreachableCount = 0;
    for (int i = 0; i < g->size; ++i) {
        if (i == start) continue;  // Ignore the starting point

        if (visited[i]) {
            snprintf(reachableList[*reachableCount], 100, "%s", g->vertices[i].name);
            (*reachableCount)++;
        } else {
            snprintf(unreachableList[*unreachableCount], 100, "%s", g->vertices[i].name);
            (*unreachableCount)++;
        }
    }
}


// Mission 2 : Supply Zone Identification
static void dfs_zone(const Graph* g, int v, bool* visited, int* zone_ids, int zone_id) {
    visited[v] = true;
    zone_ids[v] = zone_id;

    for (Edge* e = g->vertices[v].edges; e != NULL; e = e->next) {
        if (e->condition != DESTROYED && !visited[e->to]) {
            dfs_zone(g, e->to, visited, zone_ids, zone_id);
        }
    }
}

void find_supply_zones(const Graph* g) {
    bool visited[MAX_VERTICES] = { false };
    int zone_ids[MAX_VERTICES] = { 0 };
    int zone_id = 1;

    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;
        }
    }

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

int get_supply_zones(const Graph* g, int zone_ids[]) {
    bool visited[MAX_VERTICES] = { false };
    int zone_id = 1;

    for (int i = 0; i < g->size; ++i) {
        if (!visited[i]) {
            dfs_zone(g, i, visited, zone_ids, zone_id);
            zone_id++;
        }
    }

    return zone_id - 1;  // total number of zones
}

// Mission 3 : Optimal Supply Paths
void dijkstra(Graph* g, int start, float dist[], int prev[]) {
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < MAX_VERTICES; i++) {
        dist[i] = INF;
        prev[i] = -1;
    }
    dist[start] = 0;

    for (int count = 0; count < g->size - 1; count++) {
        int u = -1;
        float min = INF;

        for (int i = 0; i < g->size; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1) break; // No more reachable nodes
        visited[u] = 1;

        Edge* e = g->vertices[u].edges;
        while (e != NULL) {
            int v = e->to;
            if (e->condition != DESTROYED && !visited[v]) {
                float weight = e->distance;
            
                // Apply a penalty for damaged edges
                if (e->condition == DAMAGED) {
                    weight *= 1.5f;  // You can tweak this multiplier
                }
            
                float alt = dist[u] + weight;
                if (alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
                    
            e = e->next;
        }
    }
}

void update_edge_condition(Graph* g, int from, int to, int condition) {
    for (Edge* e = g->vertices[from].edges; e != NULL; e = e->next) {
        if (e->to == to) {
            e->condition = condition;
            break;
        }
    }

    // If the graph is undirected, also update the reverse edge
    for (Edge* e = g->vertices[to].edges; e != NULL; e = e->next) {
        if (e->to == from) {
            e->condition = condition;
            break;
        }
    }
}

void reroute_on_failure(Graph* g, int from, int to, int target_station) {
    update_edge_condition(g, from, to, DESTROYED);

    float dist[MAX_VERTICES];
    int prev[MAX_VERTICES];

    dijkstra(g, 0, dist, prev);

    if (dist[target_station] == INF) {
        printf("No alternate path to station %d.\n", target_station);
    } else {
        printf("Alternate path to station %d found with cost %.1f:\n", target_station, dist[target_station]);
        print_path(prev, target_station);
    }
}

int find_vertex_by_label(Graph* g, const char* prefix, int number) {
    char expected[64];
    snprintf(expected, sizeof(expected), "%s_%d", prefix, number);

    for (int i = 0; i < g->size; ++i) {
        if (strcmp(g->vertices[i].name, expected) == 0) {
            return i;
        }
    }
    return -1;  // Not found
}

void print_path(int prev[], int target) {
    if (prev[target] == -1) {
        printf("%d ", target);
        return;
    }
    print_path(prev, prev[target]);
    printf("-> %d ", target);
}

// Mission 4 : Identify routes to shield (ensure connectivity)

//Minimum spanning tree algorithm
void mst_prim(const Graph* g) {
    int parent[MAX_VERTICES];   // Stores MST tree
    float key[MAX_VERTICES];    // Cost to include vertex in MST
    bool inMST[MAX_VERTICES];   // Included in MST or not

    for (int i = 0; i < g->size; ++i) {
        key[i] = INF;
        inMST[i] = false;
        parent[i] = -1;
    }

    key[0] = 0; // Start from vertex 0

    for (int count = 0; count < g->size - 1; ++count) {
        float min = INF;
        int u = -1;

        // Find the vertex with the minimum key value not yet in MST
        for (int v = 0; v < g->size; ++v) {
            if (!inMST[v] && key[v] < min) {
                min = key[v];
                u = v;
            }
        }

        if (u == -1) break; // Disconnected graph

        inMST[u] = true;

        // Update adjacent vertices of u
        for (Edge* e = g->vertices[u].edges; e != NULL; e = e->next) {
            int v = e->to;

            if (!inMST[v] && e->condition != DESTROYED && e->distance < key[v]) {
                key[v] = e->distance;
                parent[v] = u;

                // Mark this edge as part of the MST
                e->isInMST = true;

                // Also mark the reverse edge (since it's an undirected graph)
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

    // Print the MST routes and cost
    printf("\n*** Minimum Spanning Tree (Shielded Routes) ***\n");
    float total = 0.0f;
    for (int i = 1; i < g->size; ++i) {
        if (parent[i] != -1) {
            printf("Route from %s to %s (Cost = %.2f)\n",
                   g->vertices[parent[i]].name,
                   g->vertices[i].name,
                   key[i]);
            total += key[i];
        } else {
            printf("Vertex %s is disconnected and cannot be shielded.\n", g->vertices[i].name);
        }
    }
    printf("Total shielding cost: %.2f\n", total);
}

// Mission 5: Robot deliveries and allocation
void init_flow_graph(FlowGraph* g, int size) {
    g->size = size;
    for (int i = 0; i < size; ++i) {
        g->edge_count[i] = 0;
    }
}

void add_flow_edge(FlowGraph* g, int from, int to, int capacity) {
    FlowEdge* fwd = malloc(sizeof(FlowEdge));
    FlowEdge* rev = malloc(sizeof(FlowEdge));

    if (!fwd || !rev) {
        fprintf(stderr, "Memory allocation failed for FlowEdge\n");
        exit(EXIT_FAILURE);
    }

    *fwd = (FlowEdge){.to = to, .rev = g->edge_count[to], .capacity = capacity, .flow = 0};
    *rev = (FlowEdge){.to = from, .rev = g->edge_count[from], .capacity = 0, .flow = 0};

    g->adj[from][g->edge_count[from]++] = fwd;
    g->adj[to][g->edge_count[to]++] = rev;
}

bool flow_dfs(FlowGraph* g, int u, int t, bool* visited, int* parent, int* edgeIdx) {
    visited[u] = true;
    if (u == t) return true;

    for (int i = 0; i < g->edge_count[u]; ++i) {
        FlowEdge* e = g->adj[u][i];
        if (!visited[e->to] && e->flow < e->capacity) {
            parent[e->to] = u;
            edgeIdx[e->to] = i;
            if (flow_dfs(g, e->to, t, visited, parent, edgeIdx))
                return true;
        }
    }
    return false;
}

int ford_fulkerson(FlowGraph* g, int s, int t) {
    int maxFlow = 0;
    bool visited[MAX_FLOW_VERTICES];
    int parent[MAX_FLOW_VERTICES];
    int edgeIdx[MAX_FLOW_VERTICES];

    while (true) {
        memset(visited, 0, sizeof(visited));
        if (!flow_dfs(g, s, t, visited, parent, edgeIdx))
            break;

        int pathFlow = INT_MAX;

        for (int v = t; v != s; v = parent[v]) {
            FlowEdge* e = g->adj[parent[v]][edgeIdx[v]];
            int residual = e->capacity - e->flow;
            if (residual < pathFlow)
                pathFlow = residual;
        }

        for (int v = t; v != s; v = parent[v]) {
            FlowEdge* e = g->adj[parent[v]][edgeIdx[v]];
            FlowEdge* rev = g->adj[e->to][e->rev];
            e->flow += pathFlow;
            rev->flow -= pathFlow;
        }

        maxFlow += pathFlow;
    }

    return maxFlow;
}

void parse_flow_to_allocation(FlowGraph* g, Allocation* allocations, int* alloc_count, int source, int sink) {
    *alloc_count = 0;

    for (int i = 0; i < g->size; ++i) {
        if (i == source || i == sink) continue;

        int totalFlow = 0;
        for (int j = 0; j < g->edge_count[i]; ++j) {
            FlowEdge* e = g->adj[i][j];
            if (e->to == sink) {
                totalFlow += e->flow;
            }
        }

        if (totalFlow > 0) {
            strcpy(allocations[*alloc_count].targetName, g->vertices[i].name);
            allocations[*alloc_count].totalRobots = totalFlow;
            allocations[*alloc_count].urgency = g->vertices[i].urgency;
            allocations[*alloc_count].isStation = strstr(g->vertices[i].name, "Station") != NULL;
            (*alloc_count)++;
        }
    }
}

// Fonction pour allouer les robots en utilisant un réseau de flux (Flow Network)
void allocate_robots(Graph* g, int* robot_allocation) {
    memset(robot_allocation, 0, sizeof(int) * g->size);

    // Initialiser un réseau de flux (Flow Network)
    FlowGraph flowGraph;
    init_flow_graph(&flowGraph, g->size + 2); // +2 pour la source et le puits
    int source = g->size; // Index de la source
    int sink = g->size + 1; // Index du puits

    // Ajouter les arcs depuis la source vers les dépôts (dépôts comme sources de robots)
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            add_flow_edge(&flowGraph, source, i, INF); // Capacité infinie des dépôts
        }
    }

    // Ajouter les arcs entre les dépôts et les stations en respectant les capacités des routes
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL || e->condition == DAMAGED) {
                add_flow_edge(&flowGraph, i, e->to, e->capacity);
            }
        }
    }

    // Ajouter les arcs des stations au puits (sinks) avec une capacité basée sur leur priorité
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            int priority_capacity = (g->vertices[i].urgency == 0) ? 1000 :
                                    (g->vertices[i].urgency == 1) ? 500 : 
                                    (g->vertices[i].urgency == 2) ? 100 : 0;
            add_flow_edge(&flowGraph, i, sink, priority_capacity);
        }
    }

    // Calculer le flux maximum avec Ford-Fulkerson
    int maxFlow = ford_fulkerson(&flowGraph, source, sink);
    printf("Max Robots Delivered (Flow): %d\n", maxFlow);

    // Analyser le flux pour obtenir l'allocation de robots par station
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



// Mission 6 : Drone Inspection Scheduling (Graph Coloring + Scheduling)
void schedule_drone_inspections(const Graph* g) {
    // Réinitialiser les drones et les inspections
    memset(drone_schedule, -1, sizeof(int) * g->size);
    memset(inspection_count, 0, sizeof(int) * g->size);

    float current_time[MAX_DRONES] = { 0.0f }; // Heure de début de chaque drone
    const float MAX_TIME = 24.0f; // Limite maximale de temps (24 heures)

    // Planifier les inspections pour chaque station
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station") || strstr(g->vertices[i].name, "Dome")) {
            // Attribution des drones
            bool used[MAX_DRONES] = { false };

            // Marquer les drones utilisés par les voisins
            for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
                if (drone_schedule[e->to] != -1) {
                    used[drone_schedule[e->to]] = true;
                }
            }

            // Attribuer le premier drone disponible
            for (int d = 0; d < MAX_DRONES; ++d) {
                if (!used[d]) {
                    drone_schedule[i] = d;
                    break;
                }
            }

            // Planifier les inspections (chaque inspection dure 1 unité de temps)
            if (drone_schedule[i] != -1) {
                int drone_id = drone_schedule[i];
                float start_time = current_time[drone_id];
                float end_time = start_time + 1.0f; // Chaque inspection dure 1 heure

                // Vérifier si l'inspection dépasse la limite de temps
                if (end_time > MAX_TIME) {
                    printf("Inspection not planned at %s: Exceeds time limit.\n", g->vertices[i].name);
                    continue;
                }

                // Stocker l'inspection
                inspections[i][inspection_count[i]].drone_id = drone_id;
                inspections[i][inspection_count[i]].start_time = start_time;
                inspections[i][inspection_count[i]].end_time = end_time;
                inspection_count[i]++;

                // Avancer l'heure du drone
                current_time[drone_id] = end_time;

                printf("Inspection planned at %s: Drone %d from %.1f to %.1f\n", 
                       g->vertices[i].name, drone_id, start_time, end_time);
            }
        }
    }
}


//BONUS 1 : Drone Tour Optimization
// Fonction pour vérifier si le graphe est eulérien
bool is_eulerian(Graph* g) {
    int odd_count = 0;

    for (int i = 0; i < g->size; ++i) {
        int degree = 0;
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL) {
                degree++;
            }
        }

        if (degree % 2 != 0) {
            odd_count++;
        }
    }

    // Un graphe est eulérien si tous les sommets ont un degré pair
    return (odd_count == 0);
}

// Fonction pour rendre le graphe eulérien si nécessaire
void make_graph_eulerian(Graph* g) {
    // Identifie les sommets de degré impair
    int odd_vertices[MAX_VERTICES];
    int odd_count = 0;

    for (int i = 0; i < g->size; ++i) {
        int degree = 0;
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL) {
                degree++;
            }
        }

        if (degree % 2 != 0) {
            odd_vertices[odd_count++] = i;
        }
    }

    // Si le graphe a un nombre pair de sommets impairs, on peut le rendre eulérien
    for (int i = 0; i < odd_count; i += 2) {
        int v1 = odd_vertices[i];
        int v2 = odd_vertices[i + 1];

        // Ajoute une route fonctionnelle (double chemin)
        add_edge(g, v1, v2, 1.0f, FUNCTIONAL, 10);
        add_edge(g, v2, v1, 1.0f, FUNCTIONAL, 10);
        printf("Added route to make Eulerian: %s <-> %s\n", g->vertices[v1].name, g->vertices[v2].name);
    }
}


// Implémentation des fonctions de la pile (Stack)
Stack* create_stack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->top = NULL;
    return stack;
}

bool is_stack_empty(Stack* stack) {
    return stack->top == NULL;
}

void push(Stack* stack, int vertex) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    newNode->vertex = vertex;
    newNode->next = stack->top;
    stack->top = newNode;
}

int pop(Stack* stack) {
    if (is_stack_empty(stack)) {
        return -1; // Indicateur de pile vide
    }

    StackNode* temp = stack->top;
    int vertex = temp->vertex;
    stack->top = temp->next;
    free(temp);
    return vertex;
}

void free_stack(Stack* stack) {
    while (!is_stack_empty(stack)) {
        pop(stack);
    }
    free(stack);
}

// Fonction pour déterminer le tour eulérien (si possible)
void eulerian_tour(Graph* g, int start, int* tour, int* tour_size) {
    *tour_size = 0;
    Stack* stack = create_stack();
    push(stack, start);

    int* visited_edges = (int*)calloc(MAX_VERTICES * MAX_VERTICES, sizeof(int));
    int current;

    while (!is_stack_empty(stack)) {
        current = stack->top->vertex;
        bool found = false;

        for (Edge* e = g->vertices[current].edges; e != NULL; e = e->next) {
            if (e->condition == FUNCTIONAL && !visited_edges[current * MAX_VERTICES + e->to]) {
                visited_edges[current * MAX_VERTICES + e->to] = 1;
                visited_edges[e->to * MAX_VERTICES + current] = 1; // Si le graphe est non orienté
                push(stack, e->to);
                found = true;
                break;
            }
        }

        if (!found) {
            tour[*tour_size] = pop(stack);
            (*tour_size)++;
        }
    }

    free(visited_edges);
    free_stack(stack);
}




