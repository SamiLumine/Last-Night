#pragma once

#include "entity.hpp"
#include "run.hpp"

// Fills run.choices with distinct upgrades that still have an effect
// hasAbility: the ability upgrades are useless before the first ability
void RollUpgrades(Run& run, const Stats& stats, bool hasAbility);

// Returns the stats once the upgrade is taken
Stats ApplyUpgrade(int upgrade, Stats stats);

void UpgradeIconsLoad();
void UpgradeIconsUnload();

// Icons of the upgrades chosen so far, with their level
bool DrawTakenUpgrades(const Run& run, Vector2 corner = { 20.0f, 102.0f }); // one icon per upgrade taken, with its level; corner: top left of the row. False when none is taken

// canRegen: false hides the health regeneration, which the hero never gets
void DrawUpgradeMenu(const Run& run, const Stats& stats, const Stats& base, bool canRegen, float time); // time: since it opened
const char* UpgradeLabel(int upgrade);
