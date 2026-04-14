#pragma once
#include "raylib.h"

struct ParallaxLayer {
    Texture2D texture;
    float scrollSpeed;
    float offsetX;

    bool hasCollision = false; 
    Rectangle collision;
};

void BackgroundLoad(ParallaxLayer layers[], int count);
void BackgroundUpdate(ParallaxLayer layers[], int count, float playerVelocityX, float dt);
void BackgroundDraw(const ParallaxLayer layers[], int count);
void BackgroundUnload(ParallaxLayer layers[], int count);