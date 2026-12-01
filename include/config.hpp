#pragma once

// Every balance constant of the game lives here.

// Player
constexpr float PLAYER_MAX_HEALTH = 100.0f;
constexpr float PLAYER_SPEED      = 300.0f; // pixels per second
constexpr float PLAYER_DAMAGE     = 20.0f;
constexpr float ATTACK_INTERVAL   = 0.28f;  // seconds between two shots
constexpr float PICKUP_RADIUS     = 90.0f;
constexpr float INVULN_TIME       = 0.5f; // seconds without damage after a hit
constexpr float BLINK_PERIOD      = 0.1f; // seconds, sprite hidden half of the period

static_assert(PLAYER_MAX_HEALTH > 0.0f, "the player must start alive");
static_assert(BLINK_PERIOD > 0.0f && BLINK_PERIOD <= INVULN_TIME, "the blink must fit in the invulnerability");

// Enemies
constexpr int   MAX_ENEMIES           = 200;
constexpr float ENEMY_RADIUS          = 20.0f;
constexpr float ENEMY_SPEED           = 140.0f; // pixels per second
constexpr float ENEMY_SPEED_VARIATION = 0.3f;   // each enemy gets +/- this ratio
constexpr int   ENEMY_AIM_SPREAD      = 40;     // pixels around the player center, avoids a single stack
constexpr float ENEMY_DAMAGE          = 10.0f;
constexpr float ENEMY_HEALTH          = 50.0f;
constexpr int   ENEMY_XP              = 1;
constexpr float ENEMY_DESPAWN_DISTANCE = 1500.0f; // farther enemies are recycled

// Spawner: enemies per second = START + GROWTH * time + ACCEL * time * time
constexpr float SPAWN_RATE_START  = 0.5f;
constexpr float SPAWN_RATE_GROWTH = 0.003f;   // added per second of run
constexpr float SPAWN_RATE_ACCEL  = 0.00002f; // keeps late runs dangerous as the player grows
constexpr float SPAWN_MARGIN      = 60.0f; // pixels outside the screen

static_assert(SPAWN_RATE_START > 0.0f && SPAWN_RATE_GROWTH >= 0.0f && SPAWN_RATE_ACCEL >= 0.0f, "invalid spawn rate");
static_assert(SPAWN_MARGIN > ENEMY_RADIUS, "enemies must appear off screen");
static_assert(ENEMY_SPEED_VARIATION >= 0.0f && ENEMY_SPEED_VARIATION < 1.0f, "every enemy must move forward");

// Combat
constexpr int   MAX_PROJECTILES     = 64;
constexpr int   MAX_GEMS            = 256;
constexpr float ATTACK_RANGE        = 700.0f;
constexpr float ATTACK_INTERVAL_MIN = 0.1f;
constexpr float PROJECTILE_SPEED    = 700.0f;
constexpr float PROJECTILE_RADIUS   = 8.0f;
constexpr float PROJECTILE_LIFETIME = 1.2f;
constexpr float GEM_RADIUS          = 10.0f;
constexpr float GEM_FALL_SPEED      = 300.0f;

static_assert(MAX_PROJECTILES * ATTACK_INTERVAL_MIN > PROJECTILE_LIFETIME, "the projectile pool can run out");
static_assert(ATTACK_INTERVAL >= ATTACK_INTERVAL_MIN, "invalid attack interval");

// Progression: XP for the next level = BASE + GROWTH * (level - 1)
constexpr int   XP_BASE               = 5;
constexpr int   XP_GROWTH             = 5;
constexpr int   UPGRADE_COUNT         = 5; // size of the upgrade table
constexpr int   UPGRADE_CHOICES       = 3;
constexpr float UPGRADE_DAMAGE        = 10.0f;
constexpr float UPGRADE_ATTACK_FACTOR = 0.85f; // attack interval multiplier
constexpr float UPGRADE_SPEED         = 30.0f;
constexpr float UPGRADE_MAX_HEALTH    = 20.0f;
constexpr float UPGRADE_PICKUP_RADIUS = 30.0f;

static_assert(XP_BASE > 0 && XP_GROWTH >= 0, "a level must cost XP");
