#pragma once

// Every balance constant of the game lives here.

// Player
constexpr float PLAYER_MAX_HEALTH = 100.0f;
constexpr float INVULN_TIME       = 0.5f; // seconds without damage after a hit
constexpr float BLINK_PERIOD      = 0.1f; // seconds, sprite hidden half of the period

static_assert(PLAYER_MAX_HEALTH > 0.0f, "the player must start alive");
static_assert(BLINK_PERIOD > 0.0f && BLINK_PERIOD <= INVULN_TIME, "the blink must fit in the invulnerability");

// Enemies
constexpr int   MAX_ENEMIES           = 200;
constexpr float ENEMY_RADIUS          = 20.0f;
constexpr float ENEMY_SPEED           = 160.0f; // pixels per second
constexpr float ENEMY_SPEED_VARIATION = 0.3f;   // each enemy gets +/- this ratio
constexpr int   ENEMY_AIM_SPREAD      = 40;     // pixels around the player center, avoids a single stack
constexpr float ENEMY_DAMAGE          = 10.0f;
constexpr float ENEMY_DESPAWN_DISTANCE = 1500.0f; // farther enemies are recycled

// Spawner: interval = max(MIN, START - time * DECAY), batch = 1 + time / BATCH_PERIOD
constexpr float SPAWN_INTERVAL_START = 1.5f; // seconds
constexpr float SPAWN_INTERVAL_MIN   = 0.25f;
constexpr float SPAWN_INTERVAL_DECAY = 0.01f; // seconds removed per second of run
constexpr float SPAWN_BATCH_PERIOD   = 30.0f; // one more enemy per batch every period
constexpr float SPAWN_MARGIN         = 60.0f; // pixels outside the screen

static_assert(SPAWN_INTERVAL_MIN > 0.0f && SPAWN_INTERVAL_MIN <= SPAWN_INTERVAL_START, "invalid spawn interval");
static_assert(SPAWN_MARGIN > ENEMY_RADIUS, "enemies must appear off screen");
static_assert(ENEMY_SPEED_VARIATION >= 0.0f && ENEMY_SPEED_VARIATION < 1.0f, "every enemy must move forward");
