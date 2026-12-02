#pragma once

#include "raylib.h"
#include "config.hpp"
#include "entity.hpp"

enum class AttackClass {
    MELEE,
    RANGED
};

// Unique to each character
enum class Passive {
    LIFE_STEAL,  // each kill heals
    ARCANE_BURST // critical projectiles explode
};

enum class PlayerAnimState {
    IDLE,
    WALKING,
    RUNNING,
    JUMP_START,
    JUMP_AIR,
    FALLING,
    WALL_SLIDE,
    WALL_JUMP,
    GRAB,
    CLIMB,
    ATTACK1, // basic attack
    ATTACK2,
    ATTACK3,
    DASH,
    LANDING,
    HIT,
    DEAD,
    COUNT
};

struct Animation {
    int row;
    int frameCount;
};

// How a sprite sheet is cut: frames of the same size, one animation per row, facing right
struct SpriteSheet {
    const char* path;
    float       frameWidth;
    float       frameHeight;
    float       scale;
    Rectangle   hitbox; // in frame pixels
    Animation   animations[(int)PlayerAnimState::COUNT]; // in the order of PlayerAnimState
};

struct Character {
    const char*        name;
    const char*        className;
    AttackClass        attackClass;
    Passive            passive;
    const char*        passiveName;
    const SpriteSheet* sprite;
    Stats              base;
};

constexpr int CHARACTER_COUNT = 2;
extern const Character CHARACTERS[CHARACTER_COUNT];

// Health healed by one kill with the life steal passive
float LifeStealHeal(const Stats& stats);

const char* PassiveDescription(const Character& character, const Stats& stats);

// Passive badge next to the health bar, with its description when the mouse hovers it
void DrawPassive(const Character& character, const Stats& stats);

// Character choice at launch. textures: one per character, in the order of CHARACTERS.
void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT]);
