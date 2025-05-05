#include <stdio.h>
#include <stdlib.h>
#include "raylib.h" // Includes Raylib library for graphics and window management
#include "graph.h" // Includes graph structures and function prototypes
#include "missions.h"
#include <math.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800
#define NODE_RADIUS 12

typedef enum {
    MENU_SCREEN,
    MISSION1_SCREEN,
    MISSION2_SCREEN,
    MISSION3_SCREEN,
    /*MISSION4_SCREEN,
    MISSION5_SCREEN,
    MISSION6_SCREEN,
    BONUS1_SCREEN,*/
} ScreenState;


Vector2 node_positions[MAX_VERTICES];  // Position partially computed for each vertex

void compute_node_positions(const Graph* g) {
    int radius = 300;
    int centerX = SCREEN_WIDTH / 2;
    int centerY = SCREEN_HEIGHT / 2;
    for (int i = 0; i < g->size; ++i) {
        float angle = (2 * PI * i) / g->size;
        node_positions[i] = (Vector2){
            centerX + radius * cosf(angle),
            centerY + radius * sinf(angle)
        };
    }
}

//Mission 1:
void draw_graph(const Graph* g) {
    compute_node_positions(g);

    // Draw the edges
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            Color c;
            switch (e->condition) {
                case FUNCTIONAL: c = GREEN; break;
                case DAMAGED: c = ORANGE; break;
                case DESTROYED: c = RED; break;
                default: c = GRAY; break;
            }
            DrawLineV(node_positions[i], node_positions[e->to], c);
        }
    }

    // Draw the vertices
    for (int i = 0; i < g->size; ++i) {
        DrawCircleV(node_positions[i], NODE_RADIUS, DARKBLUE);
        DrawText(g->vertices[i].name, node_positions[i].x + 15, node_positions[i].y, 10, WHITE);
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

//Mission 2:
void draw_supply_zones(const Graph* g) {
    compute_node_positions(g);

    int zone_ids[MAX_VERTICES];
    int zone_count = get_supply_zones(g, zone_ids);

    Color zone_colors[] = {
        RED, ORANGE, GREEN, BLUE, PURPLE, YELLOW, MAROON, DARKGREEN, DARKBLUE,
        SKYBLUE, VIOLET, DARKBROWN, LIME, PINK, GOLD
    };
    int color_count = sizeof(zone_colors) / sizeof(Color);

    // Draw valid edges
    for (int i = 0; i < g->size; ++i) {
        for (Edge* e = g->vertices[i].edges; e != NULL; e = e->next) {
            if (e->condition != DESTROYED) {
                DrawLineV(node_positions[i], node_positions[e->to], GRAY);
            }
        }
    }

    // Draw the vertices by zone
    for (int i = 0; i < g->size; ++i) {
        Color c = zone_colors[(zone_ids[i] - 1) % color_count];
        DrawCircleV(node_positions[i], NODE_RADIUS + 4, c);
        DrawCircleV(node_positions[i], NODE_RADIUS, DARKBLUE);
        DrawText(g->vertices[i].name, node_positions[i].x + 15, node_positions[i].y, 10, WHITE);
    }

    //Text details
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "Detected %d supply zone%s", zone_count,
             (zone_count > 1 ? "s" : ""));
    DrawText(buffer, 20, 20, 20, WHITE);
    DrawText("Each color = one supply zone", 20, SCREEN_HEIGHT - 80, 16, GRAY);
    DrawText("Only functional or damaged links shown", 20, SCREEN_HEIGHT - 60, 16, GRAY);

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
        DrawCircleV(node_positions[path[i]], NODE_RADIUS + 4, SKYBLUE);
        DrawCircleV(node_positions[path[i]], NODE_RADIUS, DARKBLUE);
        DrawText(g->vertices[path[i]].name, node_positions[path[i]].x + 15, node_positions[path[i]].y, 10, WHITE);
    }
}

// Function to launch the graphical user interface
void launch_gui(Graph* g) {

    Texture2D space0;

    // Create a window with width 800, height 600, and a title
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Colony Network");
    
    space0 = LoadTexture("assets/FondSpaceDet1.png");
    
    // Set the game loop to run at 60 frames per second (FPS)
    SetTargetFPS(60);

    ScreenState currentScreen = MENU_SCREEN;

    // Main rendering loop: runs until the window is closed
    while (!WindowShouldClose()) {
        // Start drawing on the screen
        BeginDrawing();
        // Clear the screen with a black background
        ClearBackground(BLACK);

        switch (currentScreen) {
            case MENU_SCREEN:
                DrawTexturePro(
                    space0,
                    (Rectangle){ 0, 0, space0.width, space0.height },  // source (entière image)
                    (Rectangle){ 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },                  // destination (toute fenêtre)
                    (Vector2){ 0, 0 },
                    0.0f,
                    WHITE
                );
                

                DrawText("Select a Mission:", 350, 100, 24, PINK);

                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 200, 300, 40 })) {
                    DrawRectangle(350, 200, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION1_SCREEN;
                } else {
                    DrawRectangle(350, 200, 300, 40, GRAY);
                }
                DrawText("Mission 1: Routes", 370, 210, 20, WHITE);
        
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 260, 300, 40 })) {
                    DrawRectangle(350, 260, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION2_SCREEN;
                } else {
                    DrawRectangle(350, 260, 300, 40, GRAY);
                }
                DrawText("Mission 2: Zones", 370, 270, 20, WHITE);
                if (CheckCollisionPointRec(GetMousePosition(), (Rectangle){ 350, 320, 300, 40 })) {
                    DrawRectangle(350, 320, 300, 40, LIGHTGRAY);
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) currentScreen = MISSION3_SCREEN;
                } else {
                    DrawRectangle(350, 320, 300, 40, GRAY);
                }
                DrawText("Mission 3: Paths", 370, 330, 20, WHITE);
                break;

            case MISSION1_SCREEN:
                // Draw a graph
                draw_graph(g);
                // Draw the legend
                draw_legend();
                DrawText("Press [ESC] to return", 20, 20, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;
            
            case MISSION2_SCREEN:
                draw_supply_zones(g);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            case MISSION3_SCREEN:
                // Dijkstra from MAIN_DOME_ID (ex: 0)
                float dist[MAX_VERTICES];
                int prev[MAX_VERTICES];
                dijkstra(g, 0, dist, prev);
                
                draw_graph(g);                // display the basic graph
                draw_shortest_path(g, 5, prev);  // to station 5 (modifiable)
                draw_legend();

                DrawText("Chemin vers Station 5", 20, 20, 20, WHITE);
                DrawRectangle(20 + 130 * 3, SCREEN_HEIGHT - 60, 20, 20, SKYBLUE);
                DrawText("Shortest Path", 20 + 130 * 3 + 30, SCREEN_HEIGHT - 60 + 2, 16, WHITE);
                DrawText("Press [ESC] to return", 20, SCREEN_HEIGHT - 30, 16, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            // We can add the next missions here


        }
        // End drawing for this frame
        EndDrawing();
    }

    UnloadTexture(space0);

    // Close the window and free resources when the loop ends
    CloseWindow();
}
