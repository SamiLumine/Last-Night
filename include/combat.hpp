#pragma once

#include "raylib.h"
#include "config.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "world.hpp"

struct Projectile {
    Vector2 position;
    Vector2 velocity;
    float   life; // seconds left
    bool    active;
};

struct Gem {
    Vector2 position;
    int     xp;
    bool    active;
};

// Damage number floating above an enemy
struct Popup {
    Vector2      position;
    const Enemy* target; // enemy whose next hits are merged, null once it is dead
    float        amount;
    float        age;    // seconds since the last hit
    int          hits;
    bool         killed;
    bool         active;
};

// Fixed pools, like the enemies
struct Combat {
    Projectile projectiles[MAX_PROJECTILES] = {};
    Gem        gems[MAX_GEMS] = {};
    Popup      popups[MAX_POPUPS] = {};
    float      attackTimer = 0.0f;
};

void CombatUpdate(Combat& combat, EnemyPool& enemies, Player& player, const World& world, float dt);
void CombatDraw(const Combat& combat);
