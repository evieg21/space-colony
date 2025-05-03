#include <stdlib.h>
#include "raylib.h" // Includes Raylib library for graphics and window management
#include "graph.h" // Includes graph structures and function prototypes
#include <math.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800
#define NODE_RADIUS 12

typedef enum {
    MENU_SCREEN,
    MISSION1_SCREEN,
    MISSION2_SCREEN,
    /*MISSION3_SCREEN,
    MISSION4_SCREEN,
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


// Function to launch the graphical user interface
void launch_gui(Graph* g) {

    // Create a window with width 800, height 600, and a title
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Space Colony Network");
    // Set the game loop to run at 60 frames per second (FPS)
    SetTargetFPS(60);

    ScreenState currentScreen = MENU_SCREEN;

    // Main rendering loop: runs until the window is closed
    while (!WindowShouldClose()) {
        // Start drawing on the screen
        BeginDrawing();
        // Clear the screen with a white background
        ClearBackground(BLACK);

        switch (currentScreen) {
            case MENU_SCREEN:
                DrawText("Select a Mission:", 350, 100, 24, GREEN);
        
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
                //draw_supply_zones(g);  // À créer pour afficher les zones
                DrawText("Press [ESC] to return", 20, 20, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentScreen = MENU_SCREEN;
                break;

            // We can add the next missions here


        }
        // End drawing for this frame
        EndDrawing();
    }

    // Close the window and free resources when the loop ends
    CloseWindow();
}
