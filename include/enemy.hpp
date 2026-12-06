#pragma once

#include "raylib.h"
#include "config.hpp"
#include "player.hpp"
#include "world.hpp"

enum class Movement { FLY, WALK, SHOOT, CHARGE, SUMMON }; // SHOOT and SUMMON walk but keep their distance, CHARGE walks and rushes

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

constexpr int ENEMY_TYPE_COUNT = 6;
constexpr int BAT_TYPE = 0;  // the summoner calls these
constexpr int BOSS_TYPE = 4; // weight 0: only the boss timer spawns it
extern const EnemyType ENEMY_TYPES[ENEMY_TYPE_COUNT];

enum class Rank { NORMAL, ELITE, BOSS };

struct Enemy {
    Vector2 position;
    Vector2 aimOffset; // point aimed at, relative to the player center
    int     type;      // index in ENEMY_TYPES
    Rank    rank;
    float   size;      // drawing multiplier, elites are bigger
    float   radius;
    float   maxHealth; // for the health bars
    float   stagger;   // share of the knockback it takes
    int     xp;
    float   speed;
    float   health;
    float   armor;     // share of the damage blocked
    float   reduction; // share of the damage left after the armor that is blocked too, late enemies only
    float   knockback; // horizontal push, pixels per second
    float   flash;     // seconds of red tint left
    float   hurt;      // seconds of hit animation left
    float   dying;     // seconds of death animation left, once inactive
    float   attack;    // seconds of attack left: throw of a shooter, windup and rush of a charger
    float   attackLength; // total of that attack
    float   chargeDir; // -1 or 1, direction of the rush
    bool    loaded;    // the spore of the current throw has not left yet
    bool    touching;  // in contact with the player, plays its attack
    float   slow;      // seconds left at reduced speed
    float   stun;      // seconds left frozen, harmless to the touch
    float   weaken;    // seconds left dealing less damage
    float   shred;     // seconds left with less armor, Arrow Rain
    float   reload;    // seconds before the next shot, shooters only
    bool    moving;    // a shooter stands still between its two distances
    bool    active;
};

struct EnemyShot {
    Vector2 position;
    Vector2 velocity;
    float   damage;
    float   life;
    bool    reflected; // sent back by Rampart: hurts the enemies, not the player
    bool    active;
};

// Fixed pool: a dead enemy only frees its slot, nothing is allocated during a run
struct EnemyPool {
    Enemy enemies[MAX_ENEMIES] = {};
    EnemyShot shots[MAX_ENEMY_SHOTS] = {};
    float spawnTimer = 1.0f / SPAWN_RATE_START;
    float nextElite = ELITE_FIRST;   // run time of the next elite
    float nextBoss = BOSS_FIRST;
    float banner = 0.0f;             // seconds the boss name stays on screen
    Vector2 lastSeen = {};           // where the foes go while the wizard is invisible: where he vanished
};

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt);
// Enemies face targetX, animTime drives their animation. One texture per type, in table order.
void EnemiesDraw(const EnemyPool& pool, const Texture2D textures[ENEMY_TYPE_COUNT], float targetX, float animTime);
// Screen space: health bar of the living boss, and its name when it arrives
void DrawBossHud(const EnemyPool& pool);
