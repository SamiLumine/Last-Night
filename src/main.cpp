#include "raylib.h"
#include "../include/background.hpp"
#include "../include/player.hpp"
#include "../include/world.hpp"

static const int LAYER_COUNT = 7;

int main()
{
    InitWindow(1280, 720, "My Game");
    SetTargetFPS(60);

    ParallaxLayer layers[LAYER_COUNT];
    BackgroundLoad(layers, LAYER_COUNT);

    World world;
    InitWorld(world);

    Texture2D playerTexture = LoadTexture("assets/sprite-sheets/main-character.png");

    Stats playerStats = {
        100.0f, 100.0f,
        300.0f,
        10.0f,
        20.0f
    };

    Player player({100.0f, 100.0f}, {0.0f, 0.0f}, playerTexture, playerStats);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        player.Update(world);

        BackgroundUpdate(layers, LAYER_COUNT, player.getVelocity().x, dt);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BackgroundDraw(layers, LAYER_COUNT);
        player.Draw();

        // draw ground collision
        DrawRectangleLines(
            world.ground.x,
            world.ground.y,
            world.ground.width,
            world.ground.height,
            BLUE
        );

        EndDrawing();
    }

    UnloadTexture(playerTexture);
    BackgroundUnload(layers, LAYER_COUNT);

    CloseWindow();
    return 0;
}