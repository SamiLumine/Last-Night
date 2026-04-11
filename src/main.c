#include "raylib.h"

int main(void)
{
    InitWindow(800, 600, "My Game");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Hello, Raylib!", 300, 270, 30, DARKGRAY);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}