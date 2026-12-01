#pragma once

// Every balance constant of the game lives here.

// Player
constexpr float PLAYER_MAX_HEALTH = 100.0f;
constexpr float INVULN_TIME       = 0.5f; // seconds without damage after a hit
constexpr float BLINK_PERIOD      = 0.1f; // seconds, sprite hidden half of the period

static_assert(PLAYER_MAX_HEALTH > 0.0f, "the player must start alive");
static_assert(BLINK_PERIOD > 0.0f && BLINK_PERIOD <= INVULN_TIME, "the blink must fit in the invulnerability");
