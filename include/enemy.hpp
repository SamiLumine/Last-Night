#pragma once

#include "raylib.h"
#include "config.hpp"
#include "player.hpp"
#include "world.hpp"

struct Enemy {
    Vector2 position;
    Vector2 aimOffset; // point aimed at, relative to the player center
    float   speed;
    float   health;
    float   armor;     // share of the damage blocked
    float   knockback; // horizontal push, pixels per second
    float   flash;     // seconds of red tint left
    float   slow;      // seconds left at reduced speed
    bool    active;
};

// Fixed pool: a dead enemy only frees its slot, nothing is allocated during a run
struct EnemyPool {
    Enemy enemies[MAX_ENEMIES] = {};
    float spawnTimer = 1.0f / SPAWN_RATE_START;
};

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt);
// Enemies face targetX, animTime drives the wing flaps
void EnemiesDraw(const EnemyPool& pool, Texture2D texture, float targetX, float animTime);
