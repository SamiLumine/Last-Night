#include "raylib.h"
#include "../include/background.hpp"
#include "../include/player.hpp"
#include "../include/run.hpp"
#include "../include/world.hpp"
#include <algorithm>

static const int LAYER_COUNT = 7;

// Longest simulated step: a frozen window must not produce a huge jump
static const float MAX_DT = 0.05f;

static const Vector2 PLAYER_START = { 100.0f, 100.0f };

static void DrawTextCentered(const char* text, int y, int fontSize, Color color)
{
    DrawText(text, (GetScreenWidth() - MeasureText(text, fontSize)) / 2, y, fontSize, color);
}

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

    Player player(PLAYER_START, {0.0f, 0.0f}, playerTexture, playerStats);

    Run run;

    while (!WindowShouldClose())
    {
        float dt = std::min(GetFrameTime(), MAX_DT);

        if (run.phase == RunPhase::GAME_OVER && IsKeyPressed(KEY_R)) {
            run = Run{};
            player.Reset(PLAYER_START, playerStats);
        }

        if (run.phase == RunPhase::PLAYING) {
            run.time += dt;

            player.Update(world, dt);

            BackgroundUpdate(layers, LAYER_COUNT, player.getVelocity().x, dt);

            // DEBUG: temporary, forces the game over until the player can die
            if (IsKeyPressed(KEY_K)) run.phase = RunPhase::GAME_OVER;
        }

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

        int seconds = (int)run.time;
        DrawTextCentered(TextFormat("%02d:%02d", seconds / 60, seconds % 60), 20, 40, WHITE);

        if (run.phase == RunPhase::GAME_OVER) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
            DrawTextCentered("GAME OVER", 260, 80, RED);
            DrawTextCentered(TextFormat("Survived %02d:%02d", seconds / 60, seconds % 60), 360, 40, WHITE);
            DrawTextCentered("Press R to restart", 430, 30, WHITE);
        }

        EndDrawing();
    }

    UnloadTexture(playerTexture);
    BackgroundUnload(layers, LAYER_COUNT);

    CloseWindow();
    return 0;
}