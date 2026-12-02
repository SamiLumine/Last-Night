#pragma once

#include "entity.hpp"

enum class AttackClass {
    MELEE,
    RANGED
};

// Unique to each character
enum class Passive {
    LIFE_STEAL // each kill heals a share of the max health
};

struct Character {
    const char* name;
    AttackClass attackClass;
    Passive     passive;
    const char* passiveName;
};

constexpr Character SWORDSMAN = { "Swordsman", AttackClass::MELEE, Passive::LIFE_STEAL, "Life Steal" };

// Health healed by one kill with the life steal passive
float LifeStealHeal(const Stats& stats);

// Passive badge next to the health bar, with its description when the mouse hovers it
void DrawPassive(const Character& character, const Stats& stats);
