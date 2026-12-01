#pragma once

#include "config.hpp"

enum class RunPhase {
    PLAYING,
    LEVEL_UP, // paused, waiting for an upgrade choice
    GAME_OVER
};

struct Run {
    RunPhase phase = RunPhase::PLAYING;
    float    time  = 0.0f; // seconds survived
    int      choices[UPGRADE_CHOICES] = {}; // upgrades offered by LEVEL_UP
    int      taken[UPGRADE_COUNT] = {};     // times each upgrade was chosen
};
