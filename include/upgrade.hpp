#pragma once

#include "entity.hpp"
#include "run.hpp"

// Fills run.choices with distinct upgrades that still have an effect
void RollUpgrades(Run& run, const Stats& stats);

// Returns the stats once the upgrade is taken
Stats ApplyUpgrade(int upgrade, Stats stats);

// Lists the upgrades chosen so far, with their total effect compared to the base stats
void DrawTakenUpgrades(const Run& run, const Stats& stats, const Stats& base);

void DrawUpgradeMenu(const Run& run, const Stats& stats, const Stats& base);
