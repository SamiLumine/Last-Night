#pragma once

enum class RunPhase {
    PLAYING,
    GAME_OVER
};

struct Run {
    RunPhase phase = RunPhase::PLAYING;
    float    time  = 0.0f; // seconds survived
};
