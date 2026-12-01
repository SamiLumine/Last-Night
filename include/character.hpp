#pragma once

enum class AttackClass {
    MELEE,
    RANGED
};

// Unique to each character
enum class Passive {
    LIFE_STEAL // each kill heals
};

struct Character {
    const char* name;
    AttackClass attackClass;
    Passive     passive;
};

constexpr Character SWORDSMAN = { "Swordsman", AttackClass::MELEE, Passive::LIFE_STEAL };
