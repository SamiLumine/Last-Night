#include "../include/background.hpp"
#include <cmath>

// GothicVania Cemetery by ansimuz. The first layer fills the screen height and sets the scale of all;
// every layer sits on the bottom of the screen. The ground strip, cut from the pack's tileset,
// puts its grass at the height of the world's ground and moves with it.
static const char* LAYER_PATHS[] = {
    "assets/cemetery/sky.png",
    "assets/cemetery/mountains.png",
    "assets/cemetery/graveyard.png",
    "assets/cemetery/ground.png",
};

static const float LAYER_SPEEDS[] = { 0.05f, 0.2f, 0.5f, 1.0f };

static float Scale(const ParallaxLayer layers[])
{
    return GetScreenHeight() / (float)layers[0].texture.height;
}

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

        float drawW = layers[i].texture.width * Scale(layers);

        // Guard : keeping offsetX in [-drawW, drawW]
        if (layers[i].offsetX > drawW)  layers[i].offsetX -= drawW;
        if (layers[i].offsetX < -drawW) layers[i].offsetX += drawW;
    }
}

void BackgroundDraw(const ParallaxLayer layers[], int count)
{
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const float scale = Scale(layers);

    for (int i = 0; i < count; i++) {
        float drawW = layers[i].texture.width * scale;
        float y = screenH - layers[i].texture.height * scale;

        // In case of offsetX modified by another source or guard removed in Update function
        float x = fmodf(-layers[i].offsetX, drawW);

        if (x > 0) x -= drawW;

        while (x < screenW) {
            DrawTextureEx(layers[i].texture, { x, y }, 0.0f, scale, WHITE);
            x += drawW;
        }
    }
}

void BackgroundUnload(ParallaxLayer layers[], int count)
{
    for (int i = 0; i < count; i++)
        UnloadTexture(layers[i].texture);
}