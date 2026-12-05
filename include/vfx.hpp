#pragma once

#include "raylib.h"

// Animated effects drawn over the abilities, from PVFX Foundry (CC0)
enum class Vfx {
    NONE,
    TORNADO,     // Wind Slash, loops
    QUICKDRAW,   // Iaido, stretched along its line
    BLADE_DANCE, // Phantom Dance, loops over the clone
    STUN_STARS,  // over a stunned enemy, loops
    COUNT
};

void VfxLoad();
void VfxUnload();
float VfxLength(Vfx vfx); // seconds of one play

// The frame shown at that time, centered on center. Past its end, loops or stays on the last frame.
void VfxDraw(Vfx vfx, Vector2 center, float time, float scale, bool flip, Color tint, bool loop);
// Stretched from one point to another, as tall as height
void VfxDrawAlong(Vfx vfx, Vector2 from, Vector2 to, float height, float time, Color tint);
