#include "../include/background.hpp"
#include <cmath>

static const char* LAYER_PATHS[] = {
    "assets/background/1.png",
    "assets/background/2.png",
    "assets/background/3.png",
    "assets/background/5.png",
    "assets/background/6.png",
    "assets/background/7.png",
    "assets/background/8.png",
};

static const float LAYER_SPEEDS[] = { 0.0f, 0.1f, 0.2f, 0.4f, 0.6f, 0.8f, 1.0f };

void BackgroundLoad(ParallaxLayer layers[], int count)
{
    for (int i = 0; i < count; i++) {
        layers[i].texture     = LoadTexture(LAYER_PATHS[i]);
        layers[i].scrollSpeed = LAYER_SPEEDS[i];
        layers[i].offsetX     = 0.0f;
    }
}

void BackgroundUpdate(ParallaxLayer layers[], int count, float playerVelocityX, float dt)
{
    for (int i = 0; i < count; i++) {
        layers[i].offsetX += playerVelocityX * layers[i].scrollSpeed * dt;

        float scale = GetScreenHeight() / (float)layers[i].texture.height;
        float drawW = layers[i].texture.width * scale;

        // Guard : keeping offsetX in [-drawW, drawW]
        if (layers[i].offsetX > drawW)  layers[i].offsetX -= drawW;
        if (layers[i].offsetX < -drawW) layers[i].offsetX += drawW;
    }
}

void BackgroundDraw(const ParallaxLayer layers[], int count)
{
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    for (int i = 0; i < count; i++) {
        float scale = screenH / (float)layers[i].texture.height;
        float drawW = layers[i].texture.width * scale;

        // In case of offsetX modified by another source or guard removed in Update function
        float x = fmodf(-layers[i].offsetX, drawW);

        if (x > 0) x -= drawW;

        while (x < screenW) {
            DrawTextureEx(layers[i].texture, { x, 0 }, 0.0f, scale, WHITE);
            x += drawW;
        }
    }
}

void BackgroundUnload(ParallaxLayer layers[], int count)
{
    for (int i = 0; i < count; i++)
        UnloadTexture(layers[i].texture);
}