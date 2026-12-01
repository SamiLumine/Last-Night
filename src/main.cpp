#include "raylib.h"
#include "../include/background.hpp"
#include "../include/player.hpp"
#include "../include/world.hpp"
#include <algorithm>

static const int LAYER_COUNT = 7;

// Longest simulated step: a frozen window must not produce a huge jump
static const float MAX_DT = 0.05f;

int main()
{
    // Assets are copied next to the executable
    ChangeDirectory(GetApplicationDirectory());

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
        float dt = std::min(GetFrameTime(), MAX_DT);

        player.Update(world, dt);

        BackgroundUpdate(layers, LAYER_COUNT, player.getVelocity().x, dt);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BackgroundDraw(layers, LAYER_COUNT);

        // Follow the player horizontally
        float halfWidth = GetScreenWidth() / 2.0f;
        Rectangle playerHitbox = player.getHitbox();
        Camera2D camera = {};
        camera.offset = { halfWidth, 0.0f };
        camera.target = { playerHitbox.x + playerHitbox.width / 2.0f, 0.0f };
        camera.zoom = 1.0f;
        world.ground.x = camera.target.x - halfWidth;

        BeginMode2D(camera);
        player.Draw();

        // draw ground collision
        DrawRectangleLinesEx(world.ground, 1.0f, BLUE);
        EndMode2D();

        EndDrawing();
    }

    UnloadTexture(playerTexture);
    BackgroundUnload(layers, LAYER_COUNT);

    CloseWindow();
    return 0;
}