#pragma once

#include "ability.hpp"
#include "player.hpp"
#include "run.hpp"

constexpr int ACHIEVEMENT_COUNT = 40;
constexpr int ACHIEVEMENTS_PER_PAGE = 20;
constexpr int ACHIEVEMENT_PAGES = (ACHIEVEMENT_COUNT + ACHIEVEMENTS_PER_PAGE - 1) / ACHIEVEMENTS_PER_PAGE;

// Kept across runs, in achievements.txt next to the executable
enum class Counter { KILLS, ELITES, FLIGHT_KILLS, CHESTS, SUMMONERS, RUNS, SECONDS, COUNT };

struct Achievements {
    char  unlocked[ACHIEVEMENT_COUNT][11] = {}; // the day it was unlocked, "YYYY-MM-DD"; empty while locked
    int   totals[(int)Counter::COUNT] = {};     // over every finished run
    int   runChests = 0;                        // opened in the run going on
    int   runSeconds = 0;                       // survived in the run going on
    bool  runLow = false;                       // the health fell under ACH_CLOSE_CALL in the run going on
    bool  runOpen = false;                      // a run is going on: its counters have not joined the totals yet
    int   banners[ACHIEVEMENT_COUNT] = {};      // just unlocked, each waiting for its banner
    int   bannerCount = 0;
    float bannerTime = 0.0f;                    // seconds the first banner has been shown
};

void AchievementsLoad(Achievements& a);
void AchievementsStartRun(Achievements& a);
// Unlocks what the run going on has reached; also counts the finished runs for the totals
void AchievementsUpdate(Achievements& a, const Run& run, const Player& player, const Abilities& abilities);
// Adds the run's counters to the totals and saves. Nothing when no run is going on.
void AchievementsEndRun(Achievements& a, const Player& player);

void AchievementIconsLoad();
void AchievementIconsUnload();
void DrawAchievements(const Achievements& a, const Player& player, int page, float time); // the screen, one page of achievements
void DrawAchievementBanner(Achievements& a, float dt); // the last unlocks, one after the other, over everything
