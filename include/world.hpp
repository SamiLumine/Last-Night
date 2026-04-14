#pragma once

#include "raylib.h"

// Include every obstacle such as ground, platforms, walls, etc.

struct World {
    Rectangle ground;
    // TODO : add platforms, walls, etc.
};

void InitWorld(World& world);