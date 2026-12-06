#pragma once

#include "combat.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "run.hpp"

// Found in the chests that elites and bosses leave
enum class Item {
    BOMB,      // hits every enemy on screen
    SHIELD,    // kept for the run, as the ones below: blocks a hit now and then
    ELIXIR,    // more max health, healed at once
    WHETSTONE, // more damage to elites and bosses
    HOURGLASS, // shorter ability cooldowns
    COUNT
};
constexpr int ITEM_COUNT = (int)Item::COUNT;

// Fills run.choices with distinct items
void RollItems(Run& run);

// A bomb acts at once, the other items last for the run
void ApplyItem(Item item, Combat& combat, EnemyPool& enemies, Player& player);

void ItemIconsLoad();
void ItemIconsUnload();
void DrawItemMenu(const Run& run, const Player& player, float time); // time: since it opened
bool DrawKeptItems(const Player& player, Vector2 corner); // the items that last, with their count; false when there is none
const char* ItemName(Item item);
