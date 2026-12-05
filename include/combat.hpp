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
    bool    arrow; // drawn as an arrow, else as a magic bolt
};

struct Gem {
    Vector2 position;
    int     xp;
    bool    active;
};

// Left by elites and bosses, opened by touching it
struct Chest {
    Vector2 position;
    bool    active;
};

// Explosion of a critical arrow, passive of the archer
struct Burst {
    Vector2 position;
    float   age; // seconds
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
    bool         crit;   // at least one of the merged hits was critical
    bool         active;
};

// Fixed pools, like the enemies
struct Combat {
    Projectile projectiles[MAX_PROJECTILES] = {};
    Gem        gems[MAX_GEMS] = {};
    Popup      popups[MAX_POPUPS] = {};
    Burst      bursts[MAX_BURSTS] = {};
    Chest      chests[MAX_CHESTS] = {};
    int        chestsFound = 0; // touched, waiting for the item choice
    float      flash = 0.0f;    // seconds of bomb flash left
    float      auraTimer = 0.0f; // seconds before the next hit of the knight's aura
    float      attackTimer = 0.0f;
};

// Hurts an enemy, with its feedback, gem and player passive. Returns true on a critical hit.
bool DamageEnemy(Combat& combat, Player& player, Enemy& enemy, float damage, bool critical = false); // critical: a sure critical hit

// canAttack: false while an ability is being played
void CombatUpdate(Combat& combat, EnemyPool& enemies, Player& player, const World& world, bool canAttack, float dt);
// arrow: sprite of the archer's arrows, pointing right
void CombatDraw(const Combat& combat, Texture2D arrow);
