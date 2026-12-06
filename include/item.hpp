#pragma once

#include "combat.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "run.hpp"

// Found in the chests that elites and bosses leave
enum class Item {
    MAGNET, // collects every crystal on the ground
    BOMB,   // hits every enemy on screen
    SHIELD, // kept for the run: blocks a hit now and then
    COUNT
};
constexpr int ITEM_COUNT = (int)Item::COUNT;

// Fills run.choices with distinct items
void RollItems(Run& run);

// A magnet and a bomb act at once, a shield stays for the run
void ApplyItem(Item item, Combat& combat, EnemyPool& enemies, Player& player);

void DrawItemMenu(const Run& run, const Player& player, float time); // time: since it opened
const char* ItemName(Item item);
