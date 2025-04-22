#include "raylib.h" // Includes Raylib library for graphics and window management
#include "graph.h" // Includes graph structures and function prototypes

// Function to launch the graphical user interface
void launch_gui() {

    // Create a window with width 800, height 600, and a title
    InitWindow(800, 600, "Space Colony Network");

    // Set the game loop to run at 60 frames per second (FPS)
    SetTargetFPS(60);

    // Main rendering loop: runs until the window is closed
    while (!WindowShouldClose()) {
        // Start drawing on the screen
        BeginDrawing();
        // Clear the screen with a white background
        ClearBackground(RAYWHITE);

        // Draw welcome text on the screen at coordinates (190, 280)
        DrawText("Welcome on our Space Colony ! ^^", 190, 280, 20, DARKBLUE);

        // End drawing for this frame
        EndDrawing();
    }

    // Close the window and free resources when the loop ends
    CloseWindow();
}
