#pragma once

#include "raylib.h"

// Animated effects of the abilities and attacks, from PVFX Foundry (CC0)
enum class Vfx {
    NONE,
    TORNADO,       // Wind Slash, loops
    QUICKDRAW,     // Iaido, stretched along its line
    BLADE_DANCE,   // Phantom Dance, loops over the clone
    STUN_STARS,    // over a stunned enemy, loops
    ARCANE_BEAM,   // Arcane Ray, stretched along its line
    METEOR,        // Fire Rain, a few falling on the zone
    FROST_NOVA,    // Frost Nova, on the ground
    ARROW,         // Gravity Arrow and Arrow Rain, an arrow pointing right
    ROAR,          // Taunt
    SHIELD_BUBBLE, // Rampart's barrier, loops around the knight
    GROUND_SLAM,   // Rampart's cast, on the ground
    RAGE_AURA,     // Retribution, flames at the knight's feet, loops, tinted red
    ARCANE_BOLT,   // the wizard's orb, pointing right
    EXPLOSION,     // Explosive Arrows
    TIME_STOP,     // Time Stop, a clock around the wizard
    MANA_SHIELD,   // the wizard's Arcane Ward, a dome on the ground, loops
    GRAVITY_WELL,  // Gravity Arrow's field, a vortex, loops
    POWER_AURA,    // Eagle Eye, golden flames at the archer's feet, loops
    LIGHTNING_IMPACT, // Storm Arrow, a spark on each foe it leaps to
    BLOOD_NOVA,    // Retribution, a red burst when cast
    BLINK_OUT,     // Invisibility, the wizard vanishes in a violet flash, on the ground
    ANGEL_FEATHERS, // Wings: a halo and golden feathers as the archer takes off
    SCYTHE_REAP,   // Crimson Moon's cut, tinted red
    PARRY,         // Counter Stance, on the stance and each parry
    EARTH_SPIKE,   // Earthbreaker, one cluster of spikes on the ground
    COUNT
};

void VfxLoad();
void VfxUnload();
float VfxLength(Vfx vfx);  // seconds of one play
Vector2 VfxSize(Vfx vfx);  // of a frame, pixels
float VfxGround(Vfx vfx); // from the frame center down to its ground line (pixels), 0 if it floats

// The frame shown at that time, centered on center and turned by rotation (degrees).
// Past its end, loops or stays on the last frame.
void VfxDraw(Vfx vfx, Vector2 center, float time, float scale, float rotation, bool flip, Color tint, bool loop);
// Stretched from one point to another, as tall as height
void VfxDrawAlong(Vfx vfx, Vector2 from, Vector2 to, float height, float time, Color tint);
