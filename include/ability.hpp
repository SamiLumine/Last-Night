#pragma once

#include "combat.hpp"
#include "config.hpp"
#include "enemy.hpp"
#include "player.hpp"
#include "run.hpp"

constexpr int NO_ABILITY = -1;

struct AbilitySlot {
    int   ability  = NO_ABILITY;
    int   level    = 0;
    float cooldown = 0.0f; // seconds left
};

// An ability being played. Each slot plays its own, so that spells can be chained.
struct AbilityCast {
    int   casting      = NO_ABILITY;
    int   castingLevel = 0;
    float castTimer    = 0.0f;
    float tickTimer    = 0.0f;
    Vector2 origin     = {}; // player center when cast
    Vector2 target     = {}; // where it hits the most enemies when cast, or a point ahead
    Vector2 effect     = {}; // where a tornado or a clone is
    float   arrival    = -1.0f; // seconds into the cast when the clone stopped, negative while it rushes
    bool    overloaded = false; // earned a stack of Resonance: every hit is critical
    int     links      = 0;     // Storm Arrow: foes hit so far, their slots in the pool and where they were
    int     linked[STORM_LINKS_MAX] = {};
    Vector2 linkPoints[STORM_LINKS_MAX] = {};

    // Last ability cast: its effect plays to the end, after the cast if it is longer
    int   shown     = NO_ABILITY;
    float shownTime = 0.0f;
};

struct Abilities {
    AbilitySlot slots[ABILITY_SLOTS];
    AbilityCast casts[ABILITY_SLOTS]; // in the order of the slots
    float       time = 0.0f;          // seconds since the run started, for the Eagle Eye flames
};

bool HasAbility(const Abilities& abilities);
// The automatic attack waits during a cast, except while a tornado, a clone or a field goes on alone
bool AbilityHoldsAttack(const Abilities& abilities);

// Casts with the A / Z / E keys, then applies the hits of every ability being played
void AbilitiesUpdate(Abilities& abilities, Combat& combat, EnemyPool& enemies, Player& player, float dt);
void AbilitiesDraw(const Abilities& abilities, const Player& player);
void AbilitiesDrawBehind(const Abilities& abilities, const Player& player); // before the hero: Eagle Eye's flames
bool DrawLearnedAbilities(const Abilities& abilities, Vector2 corner); // icons with their level, in slot order; false when none is learned
void AbilitiesDrawHud(const Abilities& abilities, const Player& player); // a slot glows while its ability or its effect lasts
void AbilityIconsLoad();
void AbilityIconsUnload();

// Fills run.choices with distinct abilities that this hero can learn
void RollAbilities(Run& run, Hero hero);

// Upgrades the ability when owned, else learns it. Returns false when a slot must be replaced first.
bool LearnAbility(Abilities& abilities, int ability);
void ReplaceAbility(Abilities& abilities, int slot, int ability);
// At the start of a run
void LearnStartingAbility(Abilities& abilities, Hero hero);

void DrawAbilityMenu(const Run& run, const Abilities& abilities, float time); // time: since it opened
void DrawReplaceMenu(const Run& run, const Abilities& abilities, float time);
void DrawAbilityCodex(Hero hero, Rectangle area); // every ability of the hero with its numbers, from the top of area
const char* AbilityName(int ability);
