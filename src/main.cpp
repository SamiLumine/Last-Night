#include "raylib.h"
#include "../include/background.hpp"

static const int LAYER_COUNT = 7;
static const float PLAYER_SPEED = 300.0f;

int main(void)
{
    InitWindow(1280, 720, "My Game");
    SetTargetFPS(60);

    ParallaxLayer layers[LAYER_COUNT];
    BackgroundLoad(layers, LAYER_COUNT);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        float velocityX = 0.0f;
        if (IsKeyDown(KEY_RIGHT)) velocityX =  PLAYER_SPEED;
        if (IsKeyDown(KEY_LEFT))  velocityX = -PLAYER_SPEED;

        BackgroundUpdate(layers, LAYER_COUNT, velocityX, dt);

        BeginDrawing();
            ClearBackground(RAYWHITE);
            BackgroundDraw(layers, LAYER_COUNT);
        EndDrawing();
    }

    BackgroundUnload(layers, LAYER_COUNT);
    CloseWindow();
    return 0;
}