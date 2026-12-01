#pragma once

#include "entity.hpp"
#include "run.hpp"

// Fills run.choices with distinct upgrades that still have an effect
// hasAbility: the ability upgrades are useless before the first ability
void RollUpgrades(Run& run, const Stats& stats, bool hasAbility);

// Returns the stats once the upgrade is taken
Stats ApplyUpgrade(int upgrade, Stats stats);

// Icons of the upgrades chosen so far, with their level
void DrawTakenUpgrades(const Run& run);

void DrawUpgradeMenu(const Run& run, const Stats& stats, const Stats& base);
