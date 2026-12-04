#pragma once

#include "raylib.h"
#include "config.hpp"
#include "player.hpp"
#include "world.hpp"

enum class Movement { FLY, WALK, SHOOT }; // SHOOT walks too, but keeps its distance

enum class EnemyAnim { MOVE, IDLE, ATTACK, HIT, DEATH, COUNT };

// Row of the sheet, frame count and speed. A missing animation reuses another row.
struct EnemyAnimation {
    int   row;
    int   frameCount;
    float fps;
};

// One row of the type table: look, behavior and stats at the start of a run
struct EnemyType {
    const char* name;
    const char* sprite;     // one row per animation, in EnemyAnim order when present
    float   frameSize;      // square frames, in pixels of the sheet
    EnemyAnimation animations[(int)EnemyAnim::COUNT];
    float   scale;
    Vector2 pivot;          // pixel of the frame drawn at the enemy position
    bool    facesLeft;
    Movement movement;
    float   radius;
    float   health;
    float   damage;
    float   speed;
    int     xp;
    float   unlock;         // seconds of run before it appears
    int     weight;         // share of the spawns among the unlocked types
};

constexpr int ENEMY_TYPE_COUNT = 4;
extern const EnemyType ENEMY_TYPES[ENEMY_TYPE_COUNT];

struct Enemy {
    Vector2 position;
    Vector2 aimOffset; // point aimed at, relative to the player center
    int     type;      // index in ENEMY_TYPES
    float   radius;
    float   speed;
    float   health;
    float   armor;     // share of the damage blocked
    float   reduction; // share of the damage left after the armor that is blocked too, late enemies only
    float   knockback; // horizontal push, pixels per second
    float   flash;     // seconds of red tint left
    float   hurt;      // seconds of hit animation left
    float   dying;     // seconds of death animation left, once inactive
    float   attack;    // seconds of throw animation left, shooters only
    bool    loaded;    // the spore of the current throw has not left yet
    bool    touching;  // in contact with the player, plays its attack
    float   slow;      // seconds left at reduced speed
    float   reload;    // seconds before the next shot, shooters only
    bool    moving;    // a shooter stands still between its two distances
    bool    active;
};

struct EnemyShot {
    Vector2 position;
    Vector2 velocity;
    float   damage;
    float   life;
    bool    active;
};

// Fixed pool: a dead enemy only frees its slot, nothing is allocated during a run
struct EnemyPool {
    Enemy enemies[MAX_ENEMIES] = {};
    EnemyShot shots[MAX_ENEMY_SHOTS] = {};
    float spawnTimer = 1.0f / SPAWN_RATE_START;
};

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt);
// Enemies face targetX, animTime drives their animation. One texture per type, in table order.
void EnemiesDraw(const EnemyPool& pool, const Texture2D textures[ENEMY_TYPE_COUNT], float targetX, float animTime);
