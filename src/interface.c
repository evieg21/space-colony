#include <stdio.h>
#include <stdlib.h>
#include "raylib.h" // Includes Raylib library for graphics and window management
#include "graph.h"  // Includes graph structures and function prototypes
#include "missions.h"
#include <math.h>
#include <string.h>
#include <time.h>

// Function prototype to check if a point is near a line (used for route interaction)
bool is_point_near_line(Vector2 p, Vector2 a, Vector2 b, float threshold);

// Screen configuration constants
#define SCREEN_WIDTH 1000       // Screen width in pixels
#define SCREEN_HEIGHT 800       // Screen height in pixels
#define NODE_RADIUS 12          // Radius of the nodes (stations, domes, depots)

#define MAX_DRONES 10           // Maximum number of active drones (for display)

#define MAX_STATIONS 100        // Maximum number of stations
#define MAX_DOMES 100           // Maximum number of domes

// Enumeration of possible screen states (menus and missions)
typedef enum {
    MENU_SCREEN,       // Main menu screen
    MISSION1_SCREEN,   // Mission 1: Route selection
    MISSION2_SCREEN,   // Mission 2: Supply zone identification
    MISSION3_SCREEN,   // Mission 3: Shortest path calculation
    MISSION4_SCREEN,   // Mission 4: Route shielding
    MISSION5_SCREEN,   // Mission 5: Robot allocation
    MISSION6_SCREEN,   // Mission 6: Drone inspection scheduling
    BONUS1_SCREEN,     // Bonus 1: Drone tour optimization
} ScreenState;

// Texture variables for graphical assets
Texture2D space0;       // Background image for the main menu
Texture2D space1;       // Background image for mission screens
Texture2D domeTex;      // Icon for domes
Texture2D stationTex;   // Icon for stations
Texture2D depotTex;     // Icon for depots
Texture2D droneTex;     // Drone image for the bonus tour
Texture2D back1;        // Secondary background texture

// Interface control variables
int selectedVertexCount = 50;    // Default value for the number of vertices
bool showVertexSelector = false; // Flag to show the vertex selector menu

// Variables for dragging and moving vertices
bool dragging = false;  // Indicates if a vertex is being dragged
int draggedVertex = -1; // ID of the currently dragged vertex

// === Mission 1: Route Interaction Variables ===
bool routeSelected = false;  // Flag indicating if a route is selected
int selectedFrom = -1;       // ID of the start vertex of the selected route
int selectedTo = -1;         // ID of the end vertex of the selected route

// Lists to store reachable and unreachable stations
char reachableList[MAX_VERTICES][100];
char unreachableList[MAX_VERTICES][100];
int reachableCount = 0;      // Number of reachable stations
int unreachableCount = 0;    // Number of unreachable stations

// Variables for scroll functionality (list of reachable/unreachable)
bool draggingReachableScroll = false;
bool draggingUnreachableScroll = false;
bool showReachableList = false;
bool showUnreachableList = false;

// Scroll control variables
float reachableScroll = 0;         // Scroll position for reachable list
float unreachableScroll = 0;       // Scroll position for unreachable list
const int ITEM_HEIGHT = 20;        // Height of each list item (pixels)
const int LIST_MAX_HEIGHT = 300;   // Maximum height of the list display

// === Mission 2: Supply Zone Identification Variables ===
int selectedZone = -1;          // ID of the currently selected zone
int zoneCount = 0;              // Total number of detected zones
int zone_ids[MAX_VERTICES];     // Zone ID for each vertex
Color zone_colors[100];         // Array of colors for zone highlighting
int color_count = sizeof(zone_colors) / sizeof(Color); // Number of available colors

// === Mission 3: Shortest Path Calculation Variables ===
int selectedStart = 0;          // Starting vertex for shortest path
int selectedEnd = 1;            // Ending vertex for shortest path
bool showStartList = false;     // Show dropdown for start selection
bool showEndList = false;       // Show dropdown for end selection

// === Mission 5: Robot Information Variables ===
int selectedVertex = -1;        // Currently selected vertex for robot info
bool showRobotInfo = false;     // Flag to show robot information
int selectedStation = -1;       // ID of the currently selected station
char stationInfo[200];          // Text displaying station and robot info

// === Mission 6: Drone Inspection Scheduling Variables ===
char domesList[MAX_VERTICES][100];  // List of dome names
char stationsList[MAX_VERTICES][100]; // List of station names
char depotsList[MAX_VERTICES][100];   // List of depot names
int domesCount = 0;               // Total number of domes
int stationsCount = 0;            // Total number of stations
int depotsCount = 0;              // Total number of depots

// === Bonus 1: Drone Tour Optimization Variables ===
int drone_tour[MAX_VERTICES];     // Array storing the drone tour (vertex IDs)
int drone_tour_size = 0;          // Total number of vertices in the tour
int current_tour_index = 0;       // Current index in the drone tour
bool is_touring = false;          // Flag indicating if the drone tour is active
float tour_progress = 0.0f;       // Progress of the drone on the current tour segment

// Variables for Eulerian Tour (Bonus 1)
int tour[MAX_VERTICES * 2]; // Array to store the Eulerian tour (double for bidirectional)
int tour_size = 0;          // Total number of steps in the Eulerian tour

// Array to store the positions of each vertex (for display)
Vector2 node_positions[MAX_VERTICES];  

// Flag indicating if the positions have been initialized
bool positions_initialized = false;

// Function to compute random positions for each vertex (graph layout)
void compute_node_positions(const Graph* g) {
    if (!positions_initialized) {
        srand(time(NULL));  // Initialize random seed

        for (int i = 0; i < g->size; ++i) {
            // Generate random positions within screen limits
            node_positions[i] = (Vector2){
                rand() % (SCREEN_WIDTH - 100) + 50,
                rand() % (SCREEN_HEIGHT - 100) + 50
            };
        }

        positions_initialized = true; // Mark as initialized
    }
}

// Function to initialize the colors for supply zones (Mission 2)
void initialize_zone_colors(Color zone_colors[], int max_colors) {
    // List of predefined colors for zone highlighting
    Color temp_colors[] = {
        (Color){255, 0, 0, 255},    // RED
        (Color){255, 165, 0, 255},  // ORANGE
        (Color){0, 255, 0, 255},    // GREEN
        (Color){0, 0, 255, 255},    // BLUE
        (Color){128, 0, 128, 255},  // PURPLE
        (Color){255, 255, 0, 255},  // YELLOW
        (Color){128, 0, 0, 255},    // MAROON
        (Color){0, 128, 0, 255},    // DARKGREEN
        (Color){0, 0, 139, 255},    // DARKBLUE
        (Color){135, 206, 235, 255},// SKYBLUE
        (Color){238, 130, 238, 255},// VIOLET
        (Color){139, 69, 19, 255},  // DARKBROWN
        (Color){0, 255, 127, 255},  // LIME  
        (Color){255, 105, 180, 255},// PINK
        (Color){255, 215, 0, 255},  // GOLD
        (Color){245, 245, 220, 255},// BEIGE
        (Color){48, 25, 52, 255}    // DARKPURPLE
    };

    // Copy colors to the zone_colors array, up to the specified max
    int count = sizeof(temp_colors) / sizeof(Color);
    for (int i = 0; i < max_colors && i < count; i++) {
        zone_colors[i] = temp_colors[i];
    }
}


// === Mission 1: Graph with Route Selection ===
// Function to draw the graph (vertices and edges) with user interaction
void draw_graph(const Graph* g) {
    compute_node_positions(g); // Ensure that vertex positions are initialized

    // Draw the edges (supply routes)
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            Color c;
            // Determine the color of the route based on its condition
            switch (e->condition) {
                case FUNCTIONAL: c = GREEN; break;
                case DAMAGED: c = ORANGE; break;
                case DESTROYED: c = RED; break;
                default: c = GRAY; break;
            }

            // Highlight the selected route (if any)
            if (routeSelected && selectedFrom == i && selectedTo == e->to) {
                DrawLineEx(node_positions[i], node_positions[e->to], 6.0f, Fade(c, 0.6f)); // Highlighted route
            } else {
                DrawLineV(node_positions[i], node_positions[e->to], c); // Normal route
            }

            // Interaction: Select a route on click (left click)
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mouse = GetMousePosition();
                if (is_point_near_line(mouse, node_positions[i], node_positions[e->to], 5.0f)) {
                    routeSelected = true;
                    selectedFrom = i;
                    selectedTo = e->to;
                }
            }

            // Interaction: Change route condition on right click
            if (CheckCollisionPointLine(GetMousePosition(), node_positions[i], node_positions[e->to], 5.0f)) {
                if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                    // Cycle through route conditions (Functional -> Damaged -> Destroyed)
                    if (e->condition == FUNCTIONAL) e->condition = DAMAGED;
                    else if (e->condition == DAMAGED) e->condition = DESTROYED;
                    else if (e->condition == DESTROYED) e->condition = FUNCTIONAL;
                }
            }
        }
    }

    // Draw the vertices (icons)
    for (int i = 0; i < g->size; ++i) {
        // Determine the icon type (dome, station, or depot)
        Texture2D icon;
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        // Display the vertex name and icon
        DrawText(g->vertices[i].name, node_positions[i].x + 20, node_positions[i].y, 15, WHITE);
        DrawTexture(icon, node_positions[i].x - icon.width / 2, node_positions[i].y - icon.height / 2, WHITE);

        // Interaction: Move vertices with drag
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };

        // Highlight vertex on hover
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));

            // Detect left click to show robot info
            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selectedVertex = i;
                showRobotInfo = true;
            }

            // Start moving the vertex (dragging)
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !dragging) {
                dragging = true;
                draggedVertex = i;
            }
        }

        // Update vertex position while dragging
        if (dragging && draggedVertex == i) {
            Vector2 mouse = GetMousePosition();
            node_positions[i] = mouse;

            // Stop dragging on mouse release
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                dragging = false;
                draggedVertex = -1;
            }
        }
    }
}

// --- Display Selected Route Information ---
// Displays information about the selected route in a box on the screen
void draw_selected_route_info(const Graph* g) {
    // Only display if a route is selected
    if (routeSelected && selectedFrom != -1 && selectedTo != -1) {
        Edge* selectedEdge = NULL;

        // Find the selected edge in the graph
        for (Edge* e = g->vertices[selectedFrom].edges; e != NULL; e = e->next) {
            if (e->to == selectedTo) {
                selectedEdge = e;
                break;
            }
        }

        // Display the selected route details
        if (selectedEdge) {
            DrawRectangle(SCREEN_WIDTH - 310, 30, 280, 100, Fade(BLACK, 0.6f)); // Background box
            DrawText(TextFormat("Route: %s to %s", 
                                g->vertices[selectedFrom].name, 
                                g->vertices[selectedTo].name), 
                     SCREEN_WIDTH - 300, 40, 16, WHITE);
            DrawText(TextFormat("Condition: %s", condition_to_str(selectedEdge->condition)), SCREEN_WIDTH - 300, 60, 16, WHITE);
            DrawText(TextFormat("Distance: %.2f h", selectedEdge->distance), SCREEN_WIDTH - 300, 80, 16, WHITE);
            DrawText(TextFormat("Capacity: %d drones/hour", selectedEdge->capacity), SCREEN_WIDTH - 300, 100, 16, WHITE);
        }
    }
}

// --- Draw Legend for Route Conditions ---
// Displays a legend explaining the colors of the routes (functional, damaged, destroyed)
void draw_legend() {
    int x = 20;
    int y = SCREEN_HEIGHT - 60;
    int spacing = 130;

    // Legend for route conditions (color-coded)
    DrawRectangle(x, y, 20, 20, GREEN);
    DrawText("Functional", x + 30, y + 2, 16, WHITE);

    DrawRectangle(x + spacing, y, 20, 20, ORANGE);
    DrawText("Damaged", x + spacing + 30, y + 2, 16, WHITE);

    DrawRectangle(x + spacing * 2, y, 20, 20, RED);
    DrawText("Destroyed", x + spacing * 2 + 30, y + 2, 16, WHITE);
}

// --- Utility Function: Check if a Point is Near a Line ---
// Determines if a point is close to a line segment, used for detecting route clicks
bool is_point_near_line(Vector2 p, Vector2 a, Vector2 b, float threshold) {
    // Calculate the difference in x and y coordinates
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrtf(dx * dx + dy * dy); // Length of the line segment

    // Calculate the projection of the point onto the line
    float projection = ((p.x - a.x) * dx + (p.y - a.y) * dy) / (len * len);
    if (projection < 0 || projection > 1) return false; // Point is outside the segment

    // Calculate the closest point on the line
    Vector2 closest = {
        a.x + projection * dx,
        a.y + projection * dy
    };

    // Calculate the distance from the point to the closest point
    float dist = sqrtf((closest.x - p.x) * (closest.x - p.x) + (closest.y - p.y) * (closest.y - p.y));
    return dist <= threshold; // True if the point is within the threshold distance
}


// === Mission 2: Displaying Supply Zones ===
// This function visualizes the supply zones in the graph and allows user interaction.
void draw_supply_zones(const Graph* g) {
    compute_node_positions(g); // Ensure that vertex positions are initialized
    zoneCount = get_supply_zones(g, zone_ids); // Determine the number of supply zones

    // Draw valid routes (only functional or damaged)
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition != DESTROYED) {
                // Draw the route in gray (only if not destroyed)
                DrawLineV(node_positions[i], node_positions[e->to], GRAY);
            }
        }
    }

    // Draw vertices, color-coded by supply zone
    for (int i = 0; i < g->size; ++i) {
        // Determine the color of the zone based on zone ID
        Color c = zone_colors[(zone_ids[i] - 1) % color_count];

        // Highlight the selected zone with a larger circle
        if (selectedZone != -1 && zone_ids[i] == selectedZone) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 12, Fade(c, 0.6f)); // Highlighted
        } else {
            DrawCircleV(node_positions[i], NODE_RADIUS + 9, c); // Normal
        }

        // Draw the vertex icon based on its type (dome, station, or depot)
        Texture2D icon;
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        // Draw the icon at the vertex position
        DrawTexture(icon, node_positions[i].x - icon.width / 2, node_positions[i].y - icon.height / 2, WHITE);
        DrawText(g->vertices[i].name, node_positions[i].x + 20, node_positions[i].y, 15, WHITE);
    }

    // Interactive Legend for Zones
    DrawRectangle(700, 20, 250, 300, Fade(BLACK, 0.6f)); // Legend background
    DrawText("Supply Zones:", 710, 30, 20, WHITE);

    // Display each zone in the legend with color and name
    for (int z = 1; z <= zoneCount; ++z) {
        Color c = zone_colors[(z - 1) % color_count];
        Rectangle zoneButton = { 710, 40 + z * 25, 200, 20 };
        
        // Highlight the selected zone in the legend
        if (selectedZone == z) {
            DrawRectangleRec(zoneButton, Fade(c, 0.5f));
        }

        // Display the zone number and its color
        DrawText(TextFormat("Zone %d", z), 715, 45 + z * 25, 16, WHITE);
        DrawRectangle(900, 45 + z * 25, 20, 20, c);

        // Interaction: Select zone by clicking in the legend
        if (CheckCollisionPointRec(GetMousePosition(), zoneButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            // Toggle zone selection (deselect if already selected)
            selectedZone = (selectedZone == z) ? -1 : z;
        }
    }

    // Display Text Information
    // Display the total number of detected supply zones
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Detected %d supply zone%s", zoneCount, (zoneCount > 1 ? "s" : ""));
    DrawText(buffer, 20, 20, 20, WHITE);
    DrawText("-> Click on a zone to highlight", 20, 60, 20, YELLOW);
}


// === Mission 3: Displaying the Shortest Path ===
// This function visualizes the shortest path calculated using Dijkstra's algorithm.
void draw_shortest_path(Graph* g, int target, const int prev[]) {
    int path[MAX_VERTICES];
    int len = 0;

    // Reconstructing the Path
    // Traverse the "prev" array backwards to build the path
    for (int v = target; v != -1; v = prev[v]) {
        path[len++] = v; // Store the vertex in the path array
    }

    // Draw the Path Edges (Lines)
    for (int i = len - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];
        // Draw each segment of the path with a light blue line
        DrawLineEx(node_positions[from], node_positions[to], 4.0f, SKYBLUE);
    }

    // Draw the Path Vertices (Icons and Highlights)
    for (int i = 0; i < len; i++) {
        int v = path[i];

        // Highlight the vertex on the path with a light blue circle
        DrawCircleV(node_positions[v], NODE_RADIUS + 9, SKYBLUE);

        // Select the appropriate icon for the vertex type (Dome, Station, Depot)
        Texture2D icon;
        if (strstr(g->vertices[v].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[v].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;

        // Draw the vertex icon at its position
        DrawTexture(icon, 
                    node_positions[v].x - icon.width / 2, 
                    node_positions[v].y - icon.height / 2, 
                    WHITE);
    }
}


// === Mission 4: Displaying the Minimum Spanning Tree (MST) ===
// This function visualizes the Minimum Spanning Tree (MST) of the graph.
// The MST is highlighted with a distinct color (purple).
void DrawGraphWithMST(Graph* graph, Vector2 positions[]) {
    // Draw the Edges (Routes)
    for (int i = 0; i < graph->size; ++i) {
        for (Edge* edge = graph->vertices[i].edges; edge != NULL; edge = edge->next) {
            int to = edge->to;

            // Avoid duplicate lines for undirected edges (only draw one direction)
            if (i < to) {
                Color color = Fade(GRAY, 0.3f);   // Default color for non-MST edges
                float thickness = 2.0f;           // Default line thickness

                // If the edge is part of the MST, highlight it
                if (edge->isInMST) {
                    color = PURPLE;
                    thickness = 4.0f; // Thicker line for MST edges
                }

                // Draw the edge (line) between the two vertices
                DrawLineEx(positions[i], positions[to], thickness, color);
            }
        }
    }

    // Draw the Vertices (Icons and Labels)
    for (int i = 0; i < graph->size; ++i) {
        Texture2D icon;
        
        // Select the appropriate icon for the vertex type (Dome, Depot, Station)
        if (strstr(graph->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(graph->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;

        // Draw the vertex icon centered at the calculated position
        DrawTexture(icon, 
                    positions[i].x - icon.width / 2, 
                    positions[i].y - icon.height / 2, 
                    WHITE);

        // Draw the vertex label (name) next to the icon
        DrawText(graph->vertices[i].name, 
                 positions[i].x + 20, 
                 positions[i].y, 
                 15, WHITE);

        // Vertex Interaction (Click and Drag)
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };

        // Highlight the vertex when the mouse is over it
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));

            // Set the vertex as selected if clicked
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selectedVertex = i;
                showRobotInfo = true;
            }
        }

        // Enable Vertex Dragging
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));
            
            // Start dragging the vertex if clicked
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !dragging) {
                dragging = true;
                draggedVertex = i;
            }
        }

        // Move Vertex with Mouse
        if (dragging && draggedVertex == i) {
            Vector2 mouse = GetMousePosition();
            node_positions[i] = mouse; // Update vertex position to mouse position

            // Stop dragging when mouse button is released
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                dragging = false;
                draggedVertex = -1;
            }
        }
    }
}


// === Mission 5: Displaying Robot Allocation ===
// This function displays the number of robots allocated to each type of vertex (Dome, Station, Depot).
void draw_robot_info(const Graph* g, const int* robot_allocation) {
    // Display the title for the section
    DrawText("Robot Allocation:", 20, 20, 20, LIME);

    int y = 50; // Vertical offset for text display

    // Displaying Robot Allocation for Domes
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Dome")) {
            DrawText(TextFormat("%s: %d robots", 
                                g->vertices[i].name, 
                                robot_allocation[i]), 
                     20, y, 16, GREEN);
            y += 20;
        }
    }

    // Displaying Robot Allocation for Stations
    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            DrawText(TextFormat("%s: %d robots", 
                                g->vertices[i].name, 
                                robot_allocation[i]), 
                     300, y, 16, PURPLE);
            y += 20;
        }
    }

    // Displaying Robot Allocation for Depots
    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            DrawText(TextFormat("%s: %d robots", 
                                g->vertices[i].name, 
                                robot_allocation[i]), 
                     600, y, 16, ORANGE);
            y += 20;
        }
    }
}

// --- Detecting Station Clicks and Displaying Information ---
// This function detects clicks on stations and displays the station's details (name, urgency, and allocated robots).
void detect_station_click(const Graph* g, int* robot_allocation) {
    Vector2 mouse = GetMousePosition(); // Get the current mouse position

    // Iterate over all vertices to check for clicks
    for (int i = 0; i < g->size; ++i) {
        Texture2D icon;
        
        // Determine the icon type based on the vertex type (Dome, Depot, or Station)
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        // Define the clickable area for the vertex (icon area)
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };

        // Detect if the mouse clicks on this vertex
        if (CheckCollisionPointRec(mouse, vertexRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedStation = i; // Store the selected station index

            // Display information if the vertex is a Station or Dome
            if (strstr(g->vertices[i].name, "Station") || strstr(g->vertices[i].name, "Dome")) {
                snprintf(stationInfo, sizeof(stationInfo), 
                         "Station: %s\nUrgency: %s\nRobots: %d",
                         g->vertices[i].name,
                         (g->vertices[i].urgency == 0) ? "Medical" :
                         (g->vertices[i].urgency == 1) ? "Oxygen" :
                         (g->vertices[i].urgency == 2) ? "Food" : "No urgency",
                         robot_allocation[i]);
            } 
            // Display a simple message for other vertex types (Depots)
            else {
                snprintf(stationInfo, sizeof(stationInfo), 
                         "Selected: %s\n(No robot info)", 
                         g->vertices[i].name);
            }
        }
    }
}


// === Mission 6: Displaying Drone Inspection Schedule ===
// This function displays the drone assigned to each type of vertex (Dome, Station, Depot).
void draw_drone_schedule(const Graph* g, const int* drone_schedule) {
    // Display the title for the section
    DrawText("Drone Inspection Schedule:", 20, 20, 20, YELLOW);

    int y = 50; // Vertical position for the text

    // Displaying Inspection Schedule for Domes
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Dome")) {
            DrawText(TextFormat("%s: Drone %d", 
                                g->vertices[i].name, 
                                drone_schedule[i] + 1), // +1 for user-friendly ID (1-based)
                     20, y, 16, GREEN);
            y += 20; // Move down for next entry
        }
    }

    // Displaying Inspection Schedule for Stations
    y = 50; // Reset vertical position
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            DrawText(TextFormat("%s: Drone %d", 
                                g->vertices[i].name, 
                                drone_schedule[i] + 1), 
                     300, y, 16, PURPLE);
            y += 20;
        }
    }

    // Displaying Inspection Schedule for Depots
    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            DrawText(TextFormat("%s: Drone %d", 
                                g->vertices[i].name, 
                                drone_schedule[i] + 1), 
                     600, y, 16, ORANGE);
            y += 20;
        }
    }
}

// --- Displaying Inspection Details for Selected Vertex ---
// This function displays the inspection schedule for a selected vertex (Station or Dome).
void draw_inspection_schedule(const Graph* g) {
    // Exit if no vertex is selected
    if (selectedVertex == -1) return;

    // Display the inspection details background
    DrawRectangle(SCREEN_WIDTH - 300, 100, 280, 200, Fade(BLACK, 0.7f));
    DrawText(TextFormat("Inspection Schedule: %s", 
                        g->vertices[selectedVertex].name), 
             SCREEN_WIDTH - 290, 110, 18, WHITE);

    // Iterate through the inspections scheduled for the selected vertex
    for (int i = 0; i < inspection_count[selectedVertex]; ++i) {
        Inspection ins = inspections[selectedVertex][i];

        // Console output for debugging (optional)
        printf("Inspection displayed: Drone %d from %.1f to %.1f\n", 
               ins.drone_id + 1, ins.start_time, ins.end_time);

        // Display the inspection information (Drone ID, Start time, End time)
        DrawText(TextFormat("Drone %d: %.1f - %.1f", 
                            ins.drone_id + 1, 
                            ins.start_time, 
                            ins.end_time),
                 SCREEN_WIDTH - 290, 130 + i * 20, 16, LIME);
    }
}

// --- Displaying Inspection Schedule upon Clicking a Station or Dome ---
// This function allows the user to click on a vertex (Station or Dome) and view its inspection schedule.
void show_inspection_info(const Graph* g) {
    // Detect mouse click on any vertex
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mouse = GetMousePosition();
        
        // Check for each vertex to see if the click is within its area
        for (int i = 0; i < g->size; ++i) {
            Texture2D icon;

            // Determine the type of vertex (Dome, Station)
            if (strstr(g->vertices[i].name, "Dome"))
                icon = domeTex;
            else if (strstr(g->vertices[i].name, "Station"))
                icon = stationTex;
            else
                continue; // Skip if it's neither Dome nor Station

            // Define the clickable area of the vertex
            Rectangle rect = {
                node_positions[i].x - icon.width / 2,
                node_positions[i].y - icon.height / 2,
                (float)icon.width,
                (float)icon.height
            };

            // If the mouse click is detected within the vertex area
            if (CheckCollisionPointRec(mouse, rect)) {
                selectedVertex = i; // Store the selected vertex index
                break; // Stop checking once the vertex is found
            }
        }
    }

    // If a vertex is selected, display its inspection schedule
    if (selectedVertex != -1) {
        draw_inspection_schedule(g);
    }
}


// === Bonus 1: Displaying and Animating the Drone Tour ===
// This function draws and animates the drone as it follows the computed Eulerian tour path.
void draw_drone_tour(Texture2D droneTex) { 
    // Exit if there is no active tour or if the tour size is zero
    if (!is_touring || drone_tour_size == 0) return;

    // === Displaying the Complete Tour Path ===
    for (int i = 0; i < drone_tour_size - 1; i++) {
        int from = drone_tour[i];
        int to = drone_tour[i + 1];
        // Draw the tour path as a continuous line (light blue)
        DrawLineEx(node_positions[from], node_positions[to], 3, SKYBLUE);
    }

    // === Animating the Drone Along the Tour Path ===
    if (current_tour_index < drone_tour_size - 1) {
        // Identify the current segment (start and end vertices)
        int from = drone_tour[current_tour_index];
        int to = drone_tour[current_tour_index + 1];

        // Calculate start and end positions for this segment
        Vector2 start = node_positions[from];
        Vector2 end = node_positions[to];

        // Calculate the intermediate position of the drone (animation)
        Vector2 drone_pos;
        drone_pos.x = start.x + (end.x - start.x) * tour_progress;
        drone_pos.y = start.y + (end.y - start.y) * tour_progress;

        // Draw the drone image at the calculated position
        DrawTexture(droneTex, 
                    drone_pos.x - droneTex.width / 2, 
                    drone_pos.y - droneTex.height / 2, 
                    WHITE);

        // === Update Animation Progress ===
        tour_progress += GetFrameTime() * 0.5f; // Adjust speed of the animation here

        // If the drone reaches the end of the current segment
        if (tour_progress >= 1.0f) {
            tour_progress = 0.0f;    // Reset progress for the next segment
            current_tour_index++;    // Move to the next segment

            // If the tour is completed, reset for another potential run
            if (current_tour_index >= drone_tour_size - 1) {
                is_touring = false;  // Stop the tour
                current_tour_index = 0; // Reset the index
                tour_progress = 0.0f;   // Reset the progress
            }
        }
    }
}


// === Function to Launch the Graphical User Interface (GUI) ===
void launch_gui(Graph* g) {

    // === Initialize the Window ===
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Colony Network");
    SetExitKey(0); // Disable the default exit key (Escape)

    // Load Background and Icons Textures
    initialize_zone_colors(zone_colors, 100);
    space0 = LoadTexture("assets/FondSpaceDet1.png");
    space1 = LoadTexture("assets/cyberpunkCity.png");
    domeTex = LoadTexture("assets/dome.png");
    stationTex = LoadTexture("assets/station.png");
    depotTex = LoadTexture("assets/depot.png");
    droneTex = LoadTexture("assets/drone.png");
    back1 = LoadTexture("assets/back5P.png");

    // Set frame rate to 60 FPS
    SetTargetFPS(60);

    // Define the initial screen state
    ScreenState currentScreen = MENU_SCREEN;

    // === Main Loop: Runs until the window is closed ===
    while (!WindowShouldClose()) {

        // === Start Drawing ===
        BeginDrawing();
        ClearBackground(BLACK); // Clear the screen with a black background
        
        // === Screen Management ===
        switch (currentScreen) {
            case MENU_SCREEN:
                // === Display Main Menu Background ===
                DrawTexturePro(
                    space0,
                    (Rectangle){ 0, 0, space0.width, space0.height },  // source (full image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (all window)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );

                // === Vertex Selector (Dropdown Menu) ===
                float selectorX = SCREEN_WIDTH - 250;
                float selectorY = 20;
                float selectorWidth = 200;
                float selectorHeight = 30;
                DrawRectangleRounded((Rectangle){ selectorX, selectorY, selectorWidth, selectorHeight }, 0.3, 10, VIOLET);
                DrawText(TextFormat("Vertices : %d", selectedVertexCount), selectorX + 40, selectorY + 5, 18, WHITE);

                // Dropdown to change the number of vertices
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ selectorX, selectorY, selectorWidth, selectorHeight })) {
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        showVertexSelector = !showVertexSelector;
                    }
                }

                // Drop-down menu to select the number of vertices
                if (showVertexSelector) {
                    DrawRectangleRounded((Rectangle){ selectorX, selectorY + 30, selectorWidth, 220 }, 0.3, 10, DARKGRAY);
                    for (int i = 0; i <= 9; ++i) {
                        int value = 10 + i * 10; // 10, 20, ..., 100
                        Rectangle optionRect = { selectorX, selectorY + 35 + i * 20, selectorWidth, 20 };
                        if (CheckCollisionPointRec(GetMousePosition(), optionRect)) {
                            DrawRectangleRec(optionRect, LIGHTGRAY);
                            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                                selectedVertexCount = value;
                                showVertexSelector = false;
                                // Re-generate the graph with the new number of vertices
                                init_graph(g);
                                generate_test_graph(g, selectedVertexCount);
                                positions_initialized = false; // Reset the positions
                            }
                        }
                        DrawText(TextFormat("%d", value), selectorX + 10, selectorY + 38 + i * 20, 18, WHITE);
                    }
                }

                // === Reset Position Button ===
                float buttonWidth = 220;
                float buttonHeight = 40;
                float buttonX = SCREEN_WIDTH - buttonWidth - 20;
                float buttonY = SCREEN_HEIGHT - buttonHeight - 20;
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ buttonX, buttonY, buttonWidth, buttonHeight })) {
                    DrawRectangleRounded((Rectangle){ buttonX, buttonY, buttonWidth, buttonHeight }, 0.3, 10, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        positions_initialized = false;  // Réinitialiser les positions
                    }
                } else {
                    DrawRectangleRounded((Rectangle){ buttonX, buttonY, buttonWidth, buttonHeight }, 0.3, 10, PURPLE);
                }
                DrawText("Change Graph Vertices", buttonX + 10, buttonY + 10, 18, WHITE);

                // === Mission Selection Buttons ===
                DrawText("Select a Mission :", 300, 100, 35, PINK);
                // Set the missions buttons
                // Button mission 1
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 200, 300, 40 })) {
                    DrawRectangle(350, 200, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION1_SCREEN;
                } else {
                    DrawRectangle(350, 200, 300, 40, DARKBLUE);
                }
                DrawText("Mission 1: Routes", 370, 210, 20, WHITE);
                
                // Button mission 2
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 260, 300, 40 })) {
                    DrawRectangle(350, 260, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION2_SCREEN;
                } else {
                    DrawRectangle(350, 260, 300, 40, DARKBLUE);
                }
                DrawText("Mission 2: Zones", 370, 270, 20, WHITE);

                // Button mission 3
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 320, 300, 40 })) {
                    DrawRectangle(350, 320, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION3_SCREEN;
                } else {
                    DrawRectangle(350, 320, 300, 40, DARKBLUE);
                }
                DrawText("Mission 3: Paths", 370, 330, 20, WHITE);

                // Button mission 4
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 380, 300, 40 })) {
                    DrawRectangle(350, 380, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION4_SCREEN;
                } else {
                    DrawRectangle(350, 380, 300, 40, DARKBLUE);
                }
                DrawText("Mission 4: Shielding", 370, 390, 20, WHITE);      

                // Button mission 5
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 440, 300, 40 })) {
                    DrawRectangle(350, 440, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION5_SCREEN;
                } else {
                    DrawRectangle(350, 440, 300, 40, DARKBLUE);
                }
                DrawText("Mission 5: Robot Allocation", 370, 450, 20, WHITE);  

                // Button mission 6
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 500, 300, 40 })) {
                    DrawRectangle(350, 500, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION6_SCREEN;
                } else {
                    DrawRectangle(350, 500, 300, 40, DARKBLUE);
                }
                DrawText("Mission 6: Inspection", 370, 510, 20, WHITE);
                
                // Button BONUS 1
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 560, 300, 40 })) {
                    DrawRectangle(350, 560, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        currentScreen = BONUS1_SCREEN;
                        eulerian_tour(g, 0, tour, &tour_size); // Commence le tour à partir du sommet 0 (Dome_0)
                    }
                } else {
                    DrawRectangle(350, 560, 300, 40, DARKBLUE);
                }
                DrawText("Bonus 1: Drone Tour", 370, 570, 20, WHITE);
                break;                

            // === Missions Screens Management ===   
            case MISSION1_SCREEN:
                // Display Background for Mission 1
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },  // Source: Full image
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // Destination: Full screen
                    (Vector2){ 0, 0 },                                 // Position (top-left corner)
                    0.0f,                                              // No rotation
                    WHITE                                              // Color tint (white, original)
                );

                // Draw the Graph (Vertices and Edges)
                draw_graph(g);
                
                // Display Route Information and Legend
                draw_selected_route_info(g);
                draw_legend();
                DrawText("-> Click on a route for details", 20, 40, 20, YELLOW);

                // Calculate reachable and unreachable stations from the main dome (Dome_0)
                bool visited[MAX_VERTICES];
                reachable_and_unreachable_stations(
                    g, 
                    0, 
                    visited, 
                    reachableList, 
                    &reachableCount, 
                    unreachableList, 
                    &unreachableCount
                );

                // Display reachable stations (Interactive List)
                Rectangle reachableHeader = { 20, 80, 200, 30 };
                DrawRectangleRec(reachableHeader, DARKGREEN);
                DrawText("Reachable Stations", 25, 88, 16, WHITE);
                
                // Toggle visibility of reachable list on click
                if (CheckCollisionPointRec(GetMousePosition(), reachableHeader) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    showReachableList = !showReachableList;
                }

                // Show list of reachable stations if toggled
                if (showReachableList) {
                    Rectangle reachableBox = { 20, 110, 200, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(reachableBox, DARKGRAY);
                    DrawRectangleLinesEx(reachableBox, 2, WHITE);

                    // Calculate the scrollable area
                    int maxVisible = 5;
                    int maxOffset = reachableCount - maxVisible;
                    if (maxOffset < 0) maxOffset = 0;
            
                    // Display the list of reachable stations
                    for (int i = 0; i < maxVisible && i < reachableCount; i++) {
                        int index = i + (int)reachableScroll;
                        if (index >= reachableCount) break;
                        DrawText(reachableList[index], 25, 115 + i * ITEM_HEIGHT, 16, WHITE);
                    }

                    // Scroll bar for reachable stations
                    Rectangle scrollBar = { 220, 110, 10, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(scrollBar, GRAY);
                    Rectangle scrollThumb = { 220, 110 + (reachableScroll / (reachableCount - maxVisible)) * (5 * ITEM_HEIGHT - 10), 10, 10 };
                    DrawRectangleRec(scrollThumb, WHITE);

                    // Allow drag scrolling on the scrollbar
                    if (CheckCollisionPointRec(GetMousePosition(), scrollThumb) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        draggingReachableScroll = true;
                    }
            
                    if (draggingReachableScroll) {
                        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) draggingReachableScroll = false;
            
                        // Adjust scroll value based on mouse position
                        Vector2 mouse = GetMousePosition();
                        float newScroll = (mouse.y - 110) / (5 * ITEM_HEIGHT - 10) * maxOffset;
                        reachableScroll = newScroll < 0 ? 0 : (newScroll > maxOffset ? maxOffset : newScroll);
                    }

                    // Scroll with mouse scroll wheel
                    reachableScroll -= GetMouseWheelMove();
                    if (reachableScroll < 0) reachableScroll = 0;
                    if (reachableScroll > maxOffset) reachableScroll = maxOffset;
                }

                // Display Unreachable Stations (Interactive List)
                Rectangle unreachableHeader = { 20, 260, 200, 30 };
                DrawRectangleRec(unreachableHeader, MAROON);
                DrawText("Unreachable Stations", 25, 268, 16, WHITE);

                // Toggle visibility of unreachable list on click
                if (CheckCollisionPointRec(GetMousePosition(), unreachableHeader) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    showUnreachableList = !showUnreachableList;
                }

                // Show list of unreachable stations if toggled
                if (showUnreachableList) {
                    Rectangle unreachableBox = { 20, 290, 200, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(unreachableBox, DARKGRAY);
                    DrawRectangleLinesEx(unreachableBox, 2, WHITE);
            
                    // Calculate the scrollable area
                    int maxVisible = 5;
                    int maxOffset = unreachableCount - maxVisible;
                    if (maxOffset < 0) maxOffset = 0;
            
                    // Display the list of unreachable stations
                    for (int i = 0; i < maxVisible && i < unreachableCount; i++) {
                        int index = i + (int)unreachableScroll;
                        if (index >= unreachableCount) break;
                        DrawText(unreachableList[index], 25, 295 + i * ITEM_HEIGHT, 16, WHITE);
                    }
            
                    // Scroll bar for unreachable stations
                    Rectangle scrollBar = { 220, 290, 10, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(scrollBar, GRAY);
                    Rectangle scrollThumb = { 220, 290 + (unreachableScroll / (unreachableCount - maxVisible)) * (5 * ITEM_HEIGHT - 10), 10, 10 };
                    DrawRectangleRec(scrollThumb, WHITE);

                    // Allow drag scrolling on the scrollbar
                    if (CheckCollisionPointRec(GetMousePosition(), scrollThumb) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        draggingUnreachableScroll = true;
                    }
            
                    if (draggingUnreachableScroll) {
                        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) draggingUnreachableScroll = false;
                        
                        // Adjust scroll value based on mouse position
                        Vector2 mouse = GetMousePosition();
                        float newScroll = (mouse.y - 290) / (5 * ITEM_HEIGHT - 10) * maxOffset;
                        unreachableScroll = newScroll < 0 ? 0 : (newScroll > maxOffset ? maxOffset : newScroll);
                    }

                    // Scroll with mouse scroll wheel
                    unreachableScroll -= GetMouseWheelMove();
                    if (unreachableScroll < 0) unreachableScroll = 0;
                    if (unreachableScroll > maxOffset) unreachableScroll = maxOffset;
                }

                // Instruction Text and Return Option
                DrawText("Press [ESC] to return", 20, 20, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;
            
            case MISSION2_SCREEN:
                // Draw Supply Zones Visualization
                draw_supply_zones(g);

                // Display Return Instruction
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                // Return to Menu on ESC Key Press
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION3_SCREEN:
                // Initialize Dijkstra Algorithm Variables
                float dist[MAX_VERTICES]; // Array to store distances from the start vertex
                int prev[MAX_VERTICES];   // Array to store the previous vertex for each vertex
                
                // Calculate Vertex Positions (for display)
                compute_node_positions(g); 
                
                // Start Vertex Selection (Drop-down Menu
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 30, 80, 200, 30 })) {
                    DrawRectangle(30, 80, 200, 30, DARKGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) showStartList = !showStartList;
                } else {
                    DrawRectangle(30, 80, 200, 30, GRAY);
                }
                DrawText(TextFormat("Start: %s", g->vertices[selectedStart].name), 35, 88, 16, WHITE);
                
                // Display start vertex options if the list is active
                if (showStartList) {
                    for (int i = 0; i < g->size; i++) {
                        Rectangle item = { 30, 110 + i * 25, 200, 25 };
                        DrawRectangleRec(item, (i == selectedStart) ? BLUE : DARKGRAY);
                        DrawText(g->vertices[i].name, item.x + 5, item.y + 5, 14, WHITE);
                        
                        // Select start vertex on click
                        if (CheckCollisionPointRec(GetMousePosition(), item) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            selectedStart = i;
                            showStartList = false;
                        }
                    }
                }
                
                // End Vertex Selection (Drop-down Menu)
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 260, 80, 200, 30 })) {
                    DrawRectangle(260, 80, 200, 30, DARKGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) showEndList = !showEndList;
                } else {
                    DrawRectangle(260, 80, 200, 30, GRAY);
                }
                DrawText(TextFormat("End: %s", g->vertices[selectedEnd].name), 265, 88, 16, WHITE);
                
                // Display end vertex options if the list is active
                if (showEndList) {
                    for (int i = 0; i < g->size; i++) {
                        Rectangle item = { 260, 110 + i * 25, 200, 25 };
                        DrawRectangleRec(item, (i == selectedEnd) ? BLUE : DARKGRAY);
                        DrawText(g->vertices[i].name, item.x + 5, item.y + 5, 14, WHITE);
                        
                        // Select end vertex on click
                        if (CheckCollisionPointRec(GetMousePosition(), item) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            selectedEnd = i;
                            showEndList = false;
                        }
                    }
                }
                
                // Calculate Shortest Path using Dijkstra Algorithm
                dijkstra(g, selectedStart, dist, prev);

                // Draw Graph and Display Shortest Path
                draw_graph(g);
                draw_shortest_path(g, selectedEnd, prev);
                draw_legend();                // Display the legend for route conditions
                draw_selected_route_info(g);  // Display details of the selected route

                // Instructions and Labels
                DrawText("Click to select a route", 30, 40, 20, WHITE);
                DrawRectangle(20 + 130 * 3, SCREEN_HEIGHT - 60, 20, 20, SKYBLUE);
                DrawText("Shortest Path", 20 + 130 * 3 + 30, SCREEN_HEIGHT - 60 + 2, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                // Return to Menu on ESC Key Press
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION4_SCREEN:
                // Display title for the mission
                DrawRectangle(20,20, 20, 20, PURPLE);
                DrawText("Routes to shield", 50, 20, 20, WHITE);
                DrawText("Press [ESC] to return", 20, 50, 20, GRAY);
                
                // Return to menu on ESC key press
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                
                // Initialize vertex positions for graphical display
                compute_node_positions(g);
                
                // Calculate the Minimum Spanning Tree (MST) for the graph
                mst_prim(g);

                // Display the graph with MST routes highlighted
                DrawGraphWithMST(g, node_positions);  // Draw the graph with MST edges in green
                break;

            case MISSION5_SCREEN:
                // Background image for mission 5
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },  // source (full image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (all window)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );

                // Array to store robot allocation results
                int robot_allocation[MAX_VERTICES];
                allocate_robots(g, robot_allocation); // Calculate optimal robot allocation

                draw_graph(g); // Display the graph with station icons

                // Detect clicks on stations to display robot info
                detect_station_click(g, robot_allocation);

                // Display robot allocation information for the selected station
                if (selectedStation != -1) {
                    DrawRectangle(SCREEN_WIDTH - 300, 50, 280, 100, Fade(BLACK, 0.6f));
                    DrawText(stationInfo, SCREEN_WIDTH - 290, 60, 18, WHITE);
                }

                // Display user instructions
                DrawText("Click on a Station or Dome to see info", 20, 20, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                
                // Return to menu on ESC key press
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION6_SCREEN:
                // Background image for mission 6
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );
            
                // Display the graph with station icons
                draw_graph(g);

                // Plan and display drone inspection schedules
                schedule_drone_inspections(g);
                show_inspection_info(g);     // Show details of selected inspections
                draw_inspection_schedule(g); // Display the inspection schedule

                // Display user instructions
                DrawText("Click on a Station or Dome to see inspection schedule", 20, 20, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                
                // Return to menu on ESC key press
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;
            
            case BONUS1_SCREEN:
                // Background image for Bonus 1
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );

                // Display the graph with station and dome icons
                draw_graph(g);

                // Start the Eulerian drone tour when SPACE is pressed
                if (IsKeyPressed(KEY_SPACE) && !is_touring) {
                    eulerian_tour(g, 0, drone_tour, &drone_tour_size); // Calculate the Eulerian tour
                    current_tour_index = 0;
                    is_touring = true; // Start the drone tour
                }

                // Draw the drone tour (animated)
                draw_drone_tour(droneTex);

                // Display user instructions
                DrawText("Press [SPACE] to start the drone tour", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                DrawText("Press [ESC] to return", 20, 20, 16, GRAY);

                // Return to menu on ESC key press (and stop the tour)
                if (IsKeyPressed(KEY_ESCAPE)) {
                    is_touring = false;
                    current_tour_index = 0;
                    tour_progress = 0.0f;
                    drone_tour_size = 0;
                    currentScreen = MENU_SCREEN;
                }
                break;
        }
        // End drawing for this frame
        EndDrawing();
    }

    // Unload the textures
    UnloadTexture(space0);
    UnloadTexture(domeTex);
    UnloadTexture(stationTex);
    UnloadTexture(depotTex);
    UnloadTexture(droneTex);
    UnloadTexture(back1);

    // Close the window and free resources when the loop ends
    CloseWindow();
}