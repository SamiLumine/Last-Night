#pragma once

#include "raylib.h"
#include "config.hpp"
#include "player.hpp"
#include "world.hpp"

struct Enemy {
    Vector2 position;
    Vector2 aimOffset; // point aimed at, relative to the player center
    float   speed;
    bool    active;
};

// Fixed pool: a dead enemy only frees its slot, nothing is allocated during a run
struct EnemyPool {
    Enemy enemies[MAX_ENEMIES] = {};
    float spawnTimer = SPAWN_INTERVAL_START;
};

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt);
void EnemiesDraw(const EnemyPool& pool);
