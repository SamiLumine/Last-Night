#pragma once

#include "config.hpp"
#include <cstdio>

enum class RunPhase {
    TITLE,    // title screen, at launch
    SELECT,   // paused, waiting for the character choice
    PLAYING,
    LEVEL_UP, // paused, waiting for an upgrade choice
    ABILITY,  // paused, waiting for an ability choice
    REPLACE,  // paused, waiting for the slot to replace
    CHEST,    // paused, waiting for an item choice
    GAME_OVER,
    PAUSED,   // Esc during the run
    CODEX,    // every hero's passive and spells, opened from the title or the pause
    ACHIEVEMENTS, // unlocked and locked achievements, opened from the title or the pause
    CREDITS   // who made the assets, opened from the title
};

struct Run {
    RunPhase phase = RunPhase::TITLE;
    float    time  = 0.0f; // seconds survived
    float    deathTime = 0.0f; // seconds since the hero died
    int      choices[UPGRADE_CHOICES] = {}; // upgrades, abilities or items offered
    int      pendingAbility = 0;            // ability to put in the replaced slot
    int      taken[UPGRADE_COUNT] = {};     // times each upgrade was chosen
    bool     record = false;                // the run beat the hero's best time
};

// mm:ss, or h:mm:ss past an hour
inline void FormatTime(char* out, size_t size, float time)
{
    int seconds = (int)time;
    if (seconds >= 3600) snprintf(out, size, "%d:%02d:%02d", seconds / 3600, seconds / 60 % 60, seconds % 60);
    else snprintf(out, size, "%02d:%02d", seconds / 60, seconds % 60);
}
