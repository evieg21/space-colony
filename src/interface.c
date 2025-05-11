#include <stdio.h>
#include <stdlib.h>
#include "raylib.h" // Includes Raylib library for graphics and window management
#include "graph.h" // Includes graph structures and function prototypes
#include "missions.h"
#include <math.h>
#include <string.h>
#include <time.h>

bool is_point_near_line(Vector2 p, Vector2 a, Vector2 b, float threshold);


#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800
#define NODE_RADIUS 12

#define MAX_DRONES 10  // Nombre maximum de drones actifs en même temps

#define MAX_STATIONS 100
#define MAX_DOMES 100

typedef struct {
    Vector2 position;       // Position actuelle du drone
    int currentEdgeStart;   // Sommet de départ de la route
    int currentEdgeEnd;     // Sommet d'arrivée de la route
    float progress;         // Progression sur la route (0.0 à 1.0)
    bool active;            // Si le drone est en mouvement
} Drone;

Drone drones[MAX_DRONES];

typedef enum {
    MENU_SCREEN,
    MISSION1_SCREEN,
    MISSION2_SCREEN,
    MISSION3_SCREEN,
    MISSION4_SCREEN,
    MISSION5_SCREEN,
    MISSION6_SCREEN,
    BONUS1_SCREEN,
} ScreenState;

//variable interface
Texture2D space0;
Texture2D space1;
Texture2D domeTex;
Texture2D stationTex;
Texture2D depotTex;
Texture2D droneTex;
Texture2D back1;


int selectedVertexCount = 50; // Valeur par défaut (50 sommets)
bool showVertexSelector = false; // Pour afficher le menu déroulant


bool dragging = false;          // Indicate if a vertex is in the process of moving
int draggedVertex = -1;         // Vertex ID in the process of moving

//variables mission 1:
bool routeSelected = false;
int selectedFrom = -1;
int selectedTo = -1;

char reachableList[MAX_VERTICES][100];
char unreachableList[MAX_VERTICES][100];
int reachableCount = 0;
int unreachableCount = 0;

bool draggingReachableScroll = false;
bool draggingUnreachableScroll = false;

bool showReachableList = false;
bool showUnreachableList = false;

// for scroll bars
float reachableScroll = 0;
float unreachableScroll = 0;
const int ITEM_HEIGHT = 20;  // Height of each elements of the list
const int LIST_MAX_HEIGHT = 300; // Maximal height of the lists

//variables mission 2:
int selectedZone = -1;  // No zone selected by default
int zoneCount = 0;      // Total number of zones detected
int zone_ids[MAX_VERTICES];  // Zone IDs for each vertex
Color zone_colors[100];  // Maximum 100 colors
int color_count = sizeof(zone_colors) / sizeof(Color);


//variables mission 3:
int selectedStart = 0;
int selectedEnd = 1;
bool showStartList = false;
bool showEndList = false;

// variable mission 5:
int selectedVertex = -1;
bool showRobotInfo = false;
int selectedStation = -1;
char stationInfo[200];


//variables mission 6:
char domesList[MAX_VERTICES][100];
char stationsList[MAX_VERTICES][100];
char depotsList[MAX_VERTICES][100];
int domesCount = 0;
int stationsCount = 0;
int depotsCount = 0;

//variables bonus 1:
int drone_tour[MAX_VERTICES];
int drone_tour_size = 0;
int current_tour_index = 0;
bool is_touring = false;
float tour_progress = 0.0f;

// Declaration des variables pour le tour eulérien
int tour[MAX_VERTICES * 2]; // Un maximum de 2 fois les sommets si les routes sont bidirectionnelles
int tour_size = 0;

Vector2 node_positions[MAX_VERTICES];  // Position partially computed for each vertex

// Variable to know if the positions have been initialised
bool positions_initialized = false;

void compute_node_positions(const Graph* g) {
    if (!positions_initialized) {
        srand(time(NULL));  // Initialise the random seed

        for (int i = 0; i < g->size; ++i) {
            // Random position in the limits of the screen 
            node_positions[i] = (Vector2){
                rand() % (SCREEN_WIDTH - 100) + 50,
                rand() % (SCREEN_HEIGHT - 100) + 50
            };
        }

        positions_initialized = true; // Mark as initialised
    }
}


// Function to obtain the colors of the supply zones
void initialize_zone_colors(Color zone_colors[], int max_colors) {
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

    int count = sizeof(temp_colors) / sizeof(Color);
    for (int i = 0; i < max_colors && i < count; i++) {
        zone_colors[i] = temp_colors[i];
    }
}

// Fonction pour initialiser les drones
void initialize_drones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        drones[i].active = false;
    }
}

// Fonction pour lancer un drone entre deux sommets
void launch_drone(int start, int end) {
    for (int i = 0; i < MAX_DRONES; i++) {
        if (!drones[i].active) {
            drones[i].position = node_positions[start];
            drones[i].currentEdgeStart = start;
            drones[i].currentEdgeEnd = end;
            drones[i].progress = 0.0;
            drones[i].active = true;
            break;
        }
    }
}


void update_drones(float deltaTime) {
    for (int i = 0; i < MAX_DRONES; i++) {
        if (drones[i].active) {
            // Calcul de la progression du drone (vitesse constante)
            drones[i].progress += deltaTime * 0.1;  // Ajuster la vitesse ici

            // Si le drone atteint la destination
            if (drones[i].progress >= 1.0) {
                drones[i].position = node_positions[drones[i].currentEdgeEnd];
                drones[i].active = false; // Arrêter le drone pour l'instant
            } else {
                // Calcul de la position intermédiaire sur la route
                Vector2 start = node_positions[drones[i].currentEdgeStart];
                Vector2 end = node_positions[drones[i].currentEdgeEnd];
                drones[i].position.x = start.x + (end.x - start.x) * drones[i].progress;
                drones[i].position.y = start.y + (end.y - start.y) * drones[i].progress;
            }
        }
    }
}



// Mission 1: Graph with route selection
void draw_graph(const Graph* g) {
    compute_node_positions(g);

    // Draw the edges (routes)
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            Color c;
            switch (e->condition) {
                case FUNCTIONAL: c = GREEN; break;
                case DAMAGED: c = ORANGE; break;
                case DESTROYED: c = RED; break;
                default: c = GRAY; break;
            }

            // Highlight the selected route
            if (routeSelected && selectedFrom == i && selectedTo == e->to) {
                DrawLineEx(node_positions[i], node_positions[e->to], 6.0f, Fade(c, 0.6f)); // Highlight
            } else {
                DrawLineV(node_positions[i], node_positions[e->to], c);
            }

            // Detection of click on route
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                Vector2 mouse = GetMousePosition();
                if (is_point_near_line(mouse, node_positions[i], node_positions[e->to], 5.0f)) {
                    routeSelected = true;
                    selectedFrom = i;
                    selectedTo = e->to;
                }
            }

            // Click to destroy or repair the route
            if (CheckCollisionPointLine(GetMousePosition(), node_positions[i], node_positions[e->to], 5.0f)) {
                if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                    if (e->condition == FUNCTIONAL) e->condition = DAMAGED;
                    else if (e->condition == DAMAGED) e->condition = DESTROYED;
                    else if (e->condition == DESTROYED) e->condition = FUNCTIONAL;
                }
            }
        }
    }

    // Draw the vertices (icons)
    for (int i = 0; i < g->size; ++i) {
        Texture2D icon;
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        // Center the image on the point
        DrawText(g->vertices[i].name, node_positions[i].x + 20, node_positions[i].y, 15, WHITE);
        DrawTexture(icon, node_positions[i].x - icon.width / 2, node_positions[i].y - icon.height / 2, WHITE);

        // Click detection to move the vertices
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));

            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selectedVertex = i;
                showRobotInfo = true;
            }
        }        
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));
            
            // Start movement
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !dragging) {
                dragging = true;
                draggedVertex = i;
            }
        }

        // move vetrex with mouse
        if (dragging && draggedVertex == i) {
            Vector2 mouse = GetMousePosition();
            node_positions[i] = mouse;

            // stop the movement
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                dragging = false;
                draggedVertex = -1;
            }
        }
    }

    // show drones/robots on screen
    for (int i = 0; i < MAX_DRONES; i++) {
        if (drones[i].active) {
            DrawCircleV(drones[i].position, 8, SKYBLUE);
        }
    }

}

void draw_selected_route_info(const Graph* g) {
    if (routeSelected && selectedFrom != -1 && selectedTo != -1) {
        Edge* selectedEdge = NULL;
        for (Edge* e = g->vertices[selectedFrom].edges; e != NULL; e = e->next) {
            if (e->to == selectedTo) {
                selectedEdge = e;
                break;
            }
        }

        if (selectedEdge) {
            DrawRectangle(SCREEN_WIDTH - 310, 30, 280, 100, Fade(BLACK, 0.6f));
            DrawText(TextFormat("Route: %s to %s", g->vertices[selectedFrom].name, g->vertices[selectedTo].name), SCREEN_WIDTH-300, 40, 16, WHITE);
            DrawText(TextFormat("Condition: %s", condition_to_str(selectedEdge->condition)), SCREEN_WIDTH-300, 60, 16, WHITE);
            DrawText(TextFormat("Distance: %.2f h", selectedEdge->distance), SCREEN_WIDTH-300, 80, 16, WHITE);
            DrawText(TextFormat("Capacity: %d drones/hour", selectedEdge->capacity), SCREEN_WIDTH-300, 100, 16, WHITE);
        }
    }
}

 
void draw_legend() {
    int x = 20;
    int y = SCREEN_HEIGHT - 60;
    int spacing = 130;

    DrawRectangle(x, y, 20, 20, GREEN);
    DrawText("Functional", x + 30, y + 2, 16, WHITE);

    DrawRectangle(x + spacing, y, 20, 20, ORANGE);
    DrawText("Damaged", x + spacing + 30, y + 2, 16, WHITE);

    DrawRectangle(x + spacing * 2, y, 20, 20, RED);
    DrawText("Destroyed", x + spacing * 2 + 30, y + 2, 16, WHITE);
}

bool is_point_near_line(Vector2 p, Vector2 a, Vector2 b, float threshold) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrtf(dx * dx + dy * dy);

    float projection = ((p.x - a.x) * dx + (p.y - a.y) * dy) / (len * len);
    if (projection < 0 || projection > 1) return false;

    Vector2 closest = {
        a.x + projection * dx,
        a.y + projection * dy
    };

    float dist = sqrtf((closest.x - p.x) * (closest.x - p.x) + (closest.y - p.y) * (closest.y - p.y));
    return dist <= threshold;
}


//Mission 2:
void draw_supply_zones(const Graph* g) {
    compute_node_positions(g);
    zoneCount = get_supply_zones(g, zone_ids);

    // Draw valid routes
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition != DESTROYED) {
                DrawLineV(node_positions[i], node_positions[e->to], GRAY);
            }
        }
    }

    // Draw vertices by zone (with highlight)
    for (int i = 0; i < g->size; ++i) {
        Color c = zone_colors[(zone_ids[i] - 1) % color_count];
        if (selectedZone != -1 && zone_ids[i] == selectedZone) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 12, Fade(c, 0.6f)); // Halo surbrillance
        } else {
            DrawCircleV(node_positions[i], NODE_RADIUS + 9, c);
        }

        // Display Icons
        Texture2D icon;
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        DrawTexture(icon, node_positions[i].x - icon.width/2, node_positions[i].y - icon.height/2, WHITE);
        DrawText(g->vertices[i].name, node_positions[i].x + 20, node_positions[i].y, 15, WHITE);
    }

    // Interactive legend by zone
    DrawRectangle(700, 20, 250, 300, Fade(BLACK, 0.6f));
    DrawText("Supply Zones:", 710, 30, 20, WHITE);

    for (int z = 1; z <= zoneCount; ++z) {
        Color c = zone_colors[(z - 1) % color_count];
        Rectangle zoneButton = { 710, 40 + z * 25, 200, 20 };
        
        // Highlight the selected zone
        if (selectedZone == z) {
            DrawRectangleRec(zoneButton, Fade(c, 0.5f));
        }

        DrawText(TextFormat("Zone %d", z), 715, 45 + z * 25, 16, WHITE);
        DrawRectangle(900, 45 + z * 25, 20, 20, c);

        // Click detection on a zone
        if (CheckCollisionPointRec(GetMousePosition(), zoneButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedZone = (selectedZone == z) ? -1 : z;
        }
    }

    // Text details
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Detected %d supply zone%s", zoneCount, (zoneCount > 1 ? "s" : ""));
    DrawText(buffer, 20, 20, 20, WHITE);
    DrawText("-> Click on a zone to highlight", 20, 60, 20, YELLOW);
}


//Mission 3:
void draw_shortest_path(Graph* g, int target, const int prev[]) {
    int path[MAX_VERTICES];
    int len = 0;

    // Recreate the path
    for (int v = target; v != -1; v = prev[v]) {
        path[len++] = v;
    }

    // Display the edges of the path
    for (int i = len - 1; i > 0; i--) {
        int from = path[i];
        int to = path[i - 1];
        DrawLineEx(node_positions[from], node_positions[to], 4.0f, SKYBLUE);
    }

    // Display the vertices of the path
    for (int i = 0; i < len; i++) {
        int v = path[i];

        // color circle light blue 
        DrawCircleV(node_positions[v], NODE_RADIUS + 9, SKYBLUE);

        // Vertices with images
        Texture2D icon;
        if (strstr(g->vertices[v].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[v].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;

        DrawTexture(icon, node_positions[v].x - icon.width / 2, node_positions[v].y - icon.height / 2, WHITE);
        //DrawText(g->vertices[v].name, node_positions[v].x + 15, node_positions[v].y, 10, WHITE);    
    }
}

// Mission 4:
void DrawGraphWithMST(Graph* graph, Vector2 positions[]) {
    // Draw the edges (including MST highlight)
    for (int i = 0; i < graph->size; ++i) {
        for (Edge* edge = graph->vertices[i].edges; edge != NULL; edge = edge->next) {
            int to = edge->to;

            // Avoid duplicate lines for undirected edges
            if (i < to) {
                Color color = Fade(GRAY, 0.3f);
                float thickness = 2.0f;

                if (edge->isInMST) {
                    color = PURPLE;
                    thickness = 4.0f;
                }

                DrawLineEx(positions[i], positions[to], thickness, color);
            }
        }
    }

    // Draw the vertices with images and labels
    for (int i = 0; i < graph->size; ++i) {
        Texture2D icon;
        if (strstr(graph->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(graph->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;

        // Draw the icon centered on the position
        DrawTexture(icon, positions[i].x - icon.width / 2, positions[i].y - icon.height / 2, WHITE);

        // Draw the label next to the icon
        DrawText(graph->vertices[i].name, positions[i].x + 20, positions[i].y, 15, WHITE);
        // Click detection to move the vertices
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));

            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                selectedVertex = i;
                showRobotInfo = true;
            }
        }        
        if (CheckCollisionPointRec(GetMousePosition(), vertexRect)) {
            DrawCircleV(node_positions[i], NODE_RADIUS + 2, Fade(YELLOW, 0.3f));
            
            // Start movement
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !dragging) {
                dragging = true;
                draggedVertex = i;
            }
        }

        // move vetrex with mouse
        if (dragging && draggedVertex == i) {
            Vector2 mouse = GetMousePosition();
            node_positions[i] = mouse;

            // stop the movement
            if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                dragging = false;
                draggedVertex = -1;
            }
        }
    }
}

// Mission 5:

// Fonction pour afficher les informations sur les robots alloués
void draw_robot_info(const Graph* g, const int* robot_allocation) {
    DrawText("Robot Allocation:", 20, 20, 20, LIME);

    int y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Dome")) {
            DrawText(TextFormat("%s: %d robots", g->vertices[i].name, robot_allocation[i]), 20, y, 16, GREEN);
            y += 20;
        }
    }

    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            DrawText(TextFormat("%s: %d robots", g->vertices[i].name, robot_allocation[i]), 300, y, 16, PURPLE);
            y += 20;
        }
    }

    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            DrawText(TextFormat("%s: %d robots", g->vertices[i].name, robot_allocation[i]), 600, y, 16, ORANGE);
            y += 20;
        }
    }
}

// Fonction pour détecter les clics sur les stations et afficher les informations
void detect_station_click(const Graph* g, int* robot_allocation) {
    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < g->size; ++i) {
        Texture2D icon;
        if (strstr(g->vertices[i].name, "Dome"))
            icon = domeTex;
        else if (strstr(g->vertices[i].name, "Depot"))
            icon = depotTex;
        else
            icon = stationTex;
        
        // Détecter le clic sur une station ou un dôme
        Rectangle vertexRect = {
            node_positions[i].x - icon.width / 2,
            node_positions[i].y - icon.height / 2,
            icon.width,
            icon.height
        };

        if (CheckCollisionPointRec(mouse, vertexRect) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            selectedStation = i;
            if (strstr(g->vertices[i].name, "Station") || strstr(g->vertices[i].name, "Dome")) {
                snprintf(stationInfo, sizeof(stationInfo), 
                         "Station: %s\nUrgency: %s\nRobots: %d",
                         g->vertices[i].name,
                         (g->vertices[i].urgency == 0) ? "Medical" :
                         (g->vertices[i].urgency == 1) ? "Oxygen" :
                         (g->vertices[i].urgency == 2) ? "Food" : "No urgency",
                         robot_allocation[i]);
            } else {
                snprintf(stationInfo, sizeof(stationInfo), "Selected: %s\n(No robot info)", g->vertices[i].name);
            }
        }
    }
}

// Mission 6:
// Afficher la planification des drones par type
void draw_drone_schedule(const Graph* g, const int* drone_schedule) {
    DrawText("Drone Inspection Schedule:", 20, 20, 20, YELLOW);

    int y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Dome")) {
            DrawText(TextFormat("%s: Drone %d", g->vertices[i].name, drone_schedule[i] + 1), 20, y, 16, GREEN);
            y += 20;
        }
    }

    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Station")) {
            DrawText(TextFormat("%s: Drone %d", g->vertices[i].name, drone_schedule[i] + 1), 300, y, 16, PURPLE);
            y += 20;
        }
    }

    y = 50;
    for (int i = 0; i < g->size; ++i) {
        if (strstr(g->vertices[i].name, "Depot")) {
            DrawText(TextFormat("%s: Drone %d", g->vertices[i].name, drone_schedule[i] + 1), 600, y, 16, ORANGE);
            y += 20;
        }
    }
}

// Fonction pour afficher le planning d'inspection des drones
void draw_inspection_schedule(const Graph* g) {
    if (selectedVertex == -1) return;

    // Afficher les informations du planning d'inspection
    DrawRectangle(SCREEN_WIDTH - 300, 100, 280, 200, Fade(BLACK, 0.7f));
    DrawText(TextFormat("Inspection Schedule: %s", g->vertices[selectedVertex].name), SCREEN_WIDTH - 290, 110, 18, WHITE);

    for (int i = 0; i < inspection_count[selectedVertex]; ++i) {
        Inspection ins = inspections[selectedVertex][i];
        printf("Inspection displayed: Drone %d from %.1f to %.1f\n", 
               ins.drone_id + 1, ins.start_time, ins.end_time);

        DrawText(TextFormat("Drone %d: %.1f - %.1f", 
                            ins.drone_id + 1, 
                            ins.start_time, 
                            ins.end_time),
                 SCREEN_WIDTH - 290, 130 + i * 20, 16, LIME);
    }
}


// Afficher le planning d'inspection lorsque l'on clique sur une station
void show_inspection_info(const Graph* g) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Vector2 mouse = GetMousePosition();
        for (int i = 0; i < g->size; ++i) {
            Texture2D icon;
            if (strstr(g->vertices[i].name, "Dome"))
                icon = domeTex;
            else if (strstr(g->vertices[i].name, "Station"))
                icon = stationTex;
            else
                continue;

            Rectangle rect = {
                node_positions[i].x - icon.width / 2,
                node_positions[i].y - icon.height / 2,
                (float)icon.width,
                (float)icon.height
            };

            if (CheckCollisionPointRec(mouse, rect)) {
                selectedVertex = i;
                break;
            }
        }
    }

    // Afficher le planning s'il y a un sommet sélectionné
    if (selectedVertex != -1) {
        draw_inspection_schedule(g);
    }
}

// Bonus 1:
void draw_drone_tour(const Graph* g, Texture2D droneTex) { 
    if (!is_touring || drone_tour_size == 0) return;

    // Affichage de l'itinéraire complet du drone
    for (int i = 0; i < drone_tour_size - 1; i++) {
        int from = drone_tour[i];
        int to = drone_tour[i + 1];
        DrawLineEx(node_positions[from], node_positions[to], 3, SKYBLUE);
    }

    // Animation du drone sur l'itinéraire
    if (current_tour_index < drone_tour_size - 1) {
        int from = drone_tour[current_tour_index];
        int to = drone_tour[current_tour_index + 1];

        Vector2 start = node_positions[from];
        Vector2 end = node_positions[to];

        // Calcul de la position intermédiaire
        Vector2 drone_pos;
        drone_pos.x = start.x + (end.x - start.x) * tour_progress;
        drone_pos.y = start.y + (end.y - start.y) * tour_progress;

        // Dessiner l'image du drone
        DrawTexture(droneTex, drone_pos.x - droneTex.width / 2, drone_pos.y - droneTex.height / 2, WHITE);

        // Progression de l'animation
        tour_progress += GetFrameTime() * 0.5f; // Ajuster la vitesse ici

        // Passer à l'étape suivante si la progression est terminée
        if (tour_progress >= 1.0f) {
            tour_progress = 0.0f;
            current_tour_index++;

            // Recommencer la tournée si elle est terminée
            if (current_tour_index >= drone_tour_size - 1) {
                is_touring = false;  // Arrêter le tour
                current_tour_index = 0;
                tour_progress = 0.0f;
            }
        }
    }
}




// Function to launch the graphical user interface
void launch_gui(Graph* g) {

    // Create a window with width 800, height 600, and a title
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Colony Network");
    SetExitKey(0);
  
    // Initialiser les drones
    initialize_drones();

    initialize_zone_colors(zone_colors, 100);

    space0 = LoadTexture("assets/FondSpaceDet1.png");
    space1 = LoadTexture("assets/cyberpunkCity.png");
    domeTex = LoadTexture("assets/dome.png");
    stationTex = LoadTexture("assets/station.png");
    depotTex = LoadTexture("assets/depot.png");
    droneTex = LoadTexture("assets/drone.png");
    back1 = LoadTexture("assets/back5P.png");

    // Set the game loop to run at 60 frames per second (FPS)
    SetTargetFPS(60);

    ScreenState currentScreen = MENU_SCREEN;


    // Main rendering loop: runs until the window is closed
    while (!WindowShouldClose()) {

        float deltaTime = GetFrameTime(); // Temps écoulé entre les frames
        update_drones(deltaTime);      // Déplacer les drones en temps réel


        // Start drawing on the screen
        BeginDrawing();
        // Clear the screen with a black background
        ClearBackground(BLACK);
        

        switch (currentScreen) {
            case MENU_SCREEN:
                DrawTexturePro(
                    space0,
                    (Rectangle){ 0, 0, space0.width, space0.height },  // source (full image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (all window)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );
                
                if (IsKeyPressed(KEY_SPACE)) {
                    int start = rand() % g->size;
                    int end = rand() % g->size;
                    if (start != end) {
                        launch_drone(start, end);
                    }
                }


                // Position and size of button de sélection
                float selectorX = SCREEN_WIDTH - 250;
                float selectorY = 20;
                float selectorWidth = 200;
                float selectorHeight = 30;

                // Main button to display the choice vertex menu
                DrawRectangleRounded((Rectangle){ selectorX, selectorY, selectorWidth, selectorHeight }, 0.3, 10, VIOLET);
                DrawText(TextFormat("Vertices : %d", selectedVertexCount), selectorX + 40, selectorY + 5, 18, WHITE);

                // Click to display the drop-down menu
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


                // Option to reset the positions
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

                DrawText("Select a Mission :", 300, 100, 35, PINK);

                // Set the missions buttons
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 200, 300, 40 })) {
                    DrawRectangle(350, 200, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION1_SCREEN;
                } else {
                    DrawRectangle(350, 200, 300, 40, DARKBLUE);
                }
                DrawText("Mission 1: Routes", 370, 210, 20, WHITE);
        
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 260, 300, 40 })) {
                    DrawRectangle(350, 260, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION2_SCREEN;
                } else {
                    DrawRectangle(350, 260, 300, 40, DARKBLUE);
                }
                DrawText("Mission 2: Zones", 370, 270, 20, WHITE);
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 320, 300, 40 })) {
                    DrawRectangle(350, 320, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION3_SCREEN;
                } else {
                    DrawRectangle(350, 320, 300, 40, DARKBLUE);
                }
                DrawText("Mission 3: Paths", 370, 330, 20, WHITE);

                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 380, 300, 40 })) {
                    DrawRectangle(350, 380, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION4_SCREEN;
                } else {
                    DrawRectangle(350, 380, 300, 40, DARKBLUE);
                }
                DrawText("Mission 4: Shielding", 370, 390, 20, WHITE);      

                //mission 5 button menu here
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 440, 300, 40 })) {
                    DrawRectangle(350, 440, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION5_SCREEN;
                } else {
                    DrawRectangle(350, 440, 300, 40, DARKBLUE);
                }
                DrawText("Mission 5: Robot Allocation", 370, 450, 20, WHITE);  

                //mission 6 button menu here
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 500, 300, 40 })) {
                    DrawRectangle(350, 500, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION6_SCREEN;
                } else {
                    DrawRectangle(350, 500, 300, 40, DARKBLUE);
                }
                DrawText("Mission 6: Inspection", 370, 510, 20, WHITE);
                
                // Bonus 1: Drone Tour Optimization Button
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

            case MISSION1_SCREEN:
                //background mission 1
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },  // source (full image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (all window)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );

                // Draw a graph
                draw_graph(g);
                // Draw the legend
                draw_selected_route_info(g);
                draw_legend();
                DrawText("-> Click on a route for details", 20, 40, 20, YELLOW);

                // Dessiner les drones en mouvement
                for (int i = 0; i < MAX_DRONES; i++) {
                    if (drones[i].active) {
                        DrawCircleV(drones[i].position, 5, GOLD); // Représenter chaque drone
                    }
                }

                // Calculate reachable and unreachable stations from the main dome (Dome_0)
                bool visited[MAX_VERTICES];
                reachable_and_unreachable_stations(g, 0, visited, reachableList, &reachableCount, unreachableList, &unreachableCount);

                // Display reachable stations
                Rectangle reachableHeader = { 20, 80, 200, 30 };
                DrawRectangleRec(reachableHeader, DARKGREEN);
                DrawText("Reachable Stations", 25, 88, 16, WHITE);
                    
                if (CheckCollisionPointRec(GetMousePosition(), reachableHeader) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    showReachableList = !showReachableList;
                }

                if (showReachableList) {
                    Rectangle reachableBox = { 20, 110, 200, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(reachableBox, DARKGRAY);
                    DrawRectangleLinesEx(reachableBox, 2, WHITE);

                    int maxVisible = 5;
                    int maxOffset = reachableCount - maxVisible;
                    if (maxOffset < 0) maxOffset = 0;
            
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

            
                    if (CheckCollisionPointRec(GetMousePosition(), scrollThumb) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        draggingReachableScroll = true;
                    }
            
                    if (draggingReachableScroll) {
                        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) draggingReachableScroll = false;
            
                        Vector2 mouse = GetMousePosition();
                        float newScroll = (mouse.y - 110) / (5 * ITEM_HEIGHT - 10) * maxOffset;
                        reachableScroll = newScroll < 0 ? 0 : (newScroll > maxOffset ? maxOffset : newScroll);
                    }

                    // Scroll with mouse scroll wheel
                    reachableScroll -= GetMouseWheelMove();
                    if (reachableScroll < 0) reachableScroll = 0;
                    if (reachableScroll > maxOffset) reachableScroll = maxOffset;
                }


                // Display unreachable stations
                Rectangle unreachableHeader = { 20, 260, 200, 30 };
                DrawRectangleRec(unreachableHeader, MAROON);
                DrawText("Unreachable Stations", 25, 268, 16, WHITE);

                if (CheckCollisionPointRec(GetMousePosition(), unreachableHeader) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    showUnreachableList = !showUnreachableList;
                }

                if (showUnreachableList) {
                    Rectangle unreachableBox = { 20, 290, 200, 5 * ITEM_HEIGHT };
                    DrawRectangleRec(unreachableBox, DARKGRAY);
                    DrawRectangleLinesEx(unreachableBox, 2, WHITE);
            
                    int maxVisible = 5;
                    int maxOffset = unreachableCount - maxVisible;
                    if (maxOffset < 0) maxOffset = 0;
            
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

            
                    if (CheckCollisionPointRec(GetMousePosition(), scrollThumb) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        draggingUnreachableScroll = true;
                    }
            
                    if (draggingUnreachableScroll) {
                        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) draggingUnreachableScroll = false;
            
                        Vector2 mouse = GetMousePosition();
                        float newScroll = (mouse.y - 290) / (5 * ITEM_HEIGHT - 10) * maxOffset;
                        unreachableScroll = newScroll < 0 ? 0 : (newScroll > maxOffset ? maxOffset : newScroll);
                    }
                    // Scroll with mouse scroll wheel
                    unreachableScroll -= GetMouseWheelMove();
                    if (unreachableScroll < 0) unreachableScroll = 0;
                    if (unreachableScroll > maxOffset) unreachableScroll = maxOffset;
                }

                DrawText("Press [ESC] to return", 20, 20, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;
            
            case MISSION2_SCREEN:
                draw_supply_zones(g);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION3_SCREEN:
                // Dijkstra method for optimal path
                float dist[MAX_VERTICES];
                int prev[MAX_VERTICES];

                
                compute_node_positions(g);  // center vertices images
                
                // --- drop-down menu START
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 30, 80, 200, 30 })) {
                    DrawRectangle(30, 80, 200, 30, DARKGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) showStartList = !showStartList;
                } else {
                    DrawRectangle(30, 80, 200, 30, GRAY);
                }
                DrawText(TextFormat("Start: %s", g->vertices[selectedStart].name), 35, 88, 16, WHITE);
                
                if (showStartList) {
                    for (int i = 0; i < g->size; i++) {
                        Rectangle item = { 30, 110 + i * 25, 200, 25 };
                        DrawRectangleRec(item, (i == selectedStart) ? BLUE : DARKGRAY);
                        DrawText(g->vertices[i].name, item.x + 5, item.y + 5, 14, WHITE);
                        if (CheckCollisionPointRec(GetMousePosition(), item) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            selectedStart = i;
                            showStartList = false;
                        }
                    }
                }
                
                // --- drop-down menu END
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 260, 80, 200, 30 })) {
                    DrawRectangle(260, 80, 200, 30, DARKGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) showEndList = !showEndList;
                } else {
                    DrawRectangle(260, 80, 200, 30, GRAY);
                }
                DrawText(TextFormat("End: %s", g->vertices[selectedEnd].name), 265, 88, 16, WHITE);
                
                if (showEndList) {
                    for (int i = 0; i < g->size; i++) {
                        Rectangle item = { 260, 110 + i * 25, 200, 25 };
                        DrawRectangleRec(item, (i == selectedEnd) ? BLUE : DARKGRAY);
                        DrawText(g->vertices[i].name, item.x + 5, item.y + 5, 14, WHITE);
                        if (CheckCollisionPointRec(GetMousePosition(), item) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                            selectedEnd = i;
                            showEndList = false;
                        }
                    }
                }
                
                // calculation of the chemin
                dijkstra(g, selectedStart, dist, prev);
                draw_graph(g);

                // Dessiner les drones en mouvement
                for (int i = 0; i < MAX_DRONES; i++) {
                    if (drones[i].active) {
                        DrawCircleV(drones[i].position, 5, GOLD); // Représenter chaque drone
                    }
                }

                draw_shortest_path(g, selectedEnd, prev);
                draw_legend();
                draw_selected_route_info(g);
                DrawText("Click to select a route", 30, 40, 20, WHITE);
                DrawRectangle(20 + 130 * 3, SCREEN_HEIGHT - 60, 20, 20, SKYBLUE);
                DrawText("Shortest Path", 20 + 130 * 3 + 30, SCREEN_HEIGHT - 60 + 2, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION4_SCREEN:

                DrawRectangle(20,20, 20, 20, PURPLE);
                DrawText("Routes to shield", 50, 20, 20, WHITE);
                //DrawText(TextFormat("End: %s", g->vertices[selectedEnd].name), 265, 88, 16, WHITE); add something to show the cost later
                DrawText("Press [ESC] to return", 20, 50, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                compute_node_positions(g);
                mst_prim(g);  // Mark the MST edges
                DrawGraphWithMST(g, node_positions);  // Draw the graph with MST edges in green

                break;


            case MISSION5_SCREEN:
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },  // source (full image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (all window)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );


                int robot_allocation[MAX_VERTICES];
                allocate_robots(g, robot_allocation);

                draw_graph(g); // Affiche le graph sans toucher à son fonctionnement

                // Détecte les clics sur les stations et met à jour les informations
                detect_station_click(g, robot_allocation);

                // Afficher les informations de la station sélectionnée
                if (selectedStation != -1) {
                    DrawRectangle(SCREEN_WIDTH - 300, 50, 280, 100, Fade(BLACK, 0.6f));
                    DrawText(stationInfo, SCREEN_WIDTH - 290, 60, 18, WHITE);
                }

                DrawText("Click on a Station or Dome to see info", 20, 20, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION6_SCREEN:
                // Background
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );
            
                draw_graph(g);
                schedule_drone_inspections(g); // Assurer que les inspections sont planifiées
                show_inspection_info(g);     // Gestion du clic pour afficher l'inspection
                draw_inspection_schedule(g); // Affichage du planning si un sommet est sélectionné

                DrawText("Click on a Station or Dome to see inspection schedule", 20, 20, 16, WHITE);

                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;
            
            case BONUS1_SCREEN:
                DrawTexturePro(
                    space1,
                    (Rectangle){ 0, 0, space1.width, space1.height },
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );


                // Afficher le graph pour voir les points et les routes
                draw_graph(g);

                // Déclencher le tour lorsque l'utilisateur appuie sur ESPACE
                if (IsKeyPressed(KEY_SPACE) && !is_touring) {
                    eulerian_tour(g, 0, drone_tour, &drone_tour_size);
                    current_tour_index = 0;
                    is_touring = true;
                }

                // Afficher le tour si le drone est en cours de déplacement
                draw_drone_tour(g, droneTex);

                DrawText("Press [SPACE] to start the drone tour", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                DrawText("Press [ESC] to return", 20, 20, 16, GRAY);

                // Revenir au menu avec ESC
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

    UnloadTexture(space0);
    UnloadTexture(domeTex);
    UnloadTexture(stationTex);
    UnloadTexture(depotTex);
    UnloadTexture(droneTex);
    UnloadTexture(back1);


    // Close the window and free resources when the loop ends
    CloseWindow();
}

