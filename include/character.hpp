#pragma once

#include "raylib.h"
#include "config.hpp"
#include "entity.hpp"

enum class AttackClass {
    MELEE,
    RANGED
};

// Unique to each character
enum class Passive {
    BLOODTHIRST,      // every hit heals, every kill adds Rage
    EXPLOSIVE_ARROWS, // critical arrows explode
    ARCANE_MASTERY,   // spells hit harder, bolts give mana back
    BASTION           // armor with each level, an aura that hurts the enemies around
};

enum class PlayerAnimState {
    IDLE,
    WALKING,
    RUNNING,
    JUMP_START,
    JUMP_AIR,
    FALLING,
    WALL_SLIDE,
    WALL_JUMP,
    GRAB,
    CLIMB,
    ATTACK1, // basic attack
    ATTACK2,
    ATTACK3,
    DASH,
    LANDING,
    HIT,
    DEAD,
    COUNT
};

struct Animation {
    int row;
    int frameCount;
};

// How a sprite sheet is cut: frames of the same size, one animation per row, facing right
struct SpriteSheet {
    const char* path;
    float       frameWidth;
    float       frameHeight;
    float       scale;
    Rectangle   hitbox; // in frame pixels
    Animation   animations[(int)PlayerAnimState::COUNT]; // in the order of PlayerAnimState
};

// Added to the stats at each level up, so that every hero grows its own way
struct Growth {
    float maxHealth;
    float armor;
    float attackDamage;
    float critChance;
    float dodge;
};

// Who a hero is, for what only some heroes can have (abilities)
enum class Hero {
    SWORDSMAN,
    WIZARD,
    ARCHER,
    KNIGHT
};

constexpr unsigned HeroBit(Hero hero) { return 1u << (int)hero; }

struct Character {
    Hero               hero;
    const char*        name;
    const char*        className;
    AttackClass        attackClass;
    Passive            passive;
    const char*        passiveName;
    const SpriteSheet* sprite;
    Stats              base;
    Growth             growth;
    bool               canRegen; // false: no health regeneration at all, Vitality included
    float              meleeReach; // pixels in front of his center that his automatic swing reaches, melee only
};

constexpr int CHARACTER_COUNT = 4;
extern const Character CHARACTERS[CHARACTER_COUNT];

const char* PassiveDescription(const Character& character);
// The whole passive with its numbers, for the codex
void PassiveDetails(const Character& character, char* out, size_t size);

// Bastion, passive of the knight: the aura grows with the max health
inline float AuraRadius(const Stats& stats)
{
    float radius = KNIGHT_AURA_RADIUS + stats.maxHealth * KNIGHT_AURA_RADIUS_PER_HEALTH;
    return radius < KNIGHT_AURA_RADIUS_MAX ? radius : KNIGHT_AURA_RADIUS_MAX;
}
inline float AuraDamage(const Stats& stats) { return stats.maxHealth * KNIGHT_AURA_DAMAGE_PER_HEALTH; }
// The damage it takes to fall, armor included: Taunt and the spores sent back by Rampart grow with it
inline float EffectiveHealth(const Stats& stats) { return stats.maxHealth / (1.0f - stats.armor); }

// Passive badge next to the health bar, with its description when the mouse hovers it
void PassiveIconsLoad();
void PassiveIconsUnload();
void DrawPassive(const Character& character, int stacks); // stacks: Resonance of the wizard or Rage of the swordsman, shown beside it

// Every stat, in a narrow column on the right of the screen
void DrawStatsPanel(const Character& character, const Stats& stats, int stacks); // stacks: as DrawPassive

// Character choice at launch. textures: one per character, in the order of CHARACTERS.
void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT], const float best[CHARACTER_COUNT], int selected, float time); // best: seconds, 0 = none; selected: the highlighted card; time: since it opened
void DrawCharacterIdle(const Character& character, const Texture2D& texture, Vector2 feet, float scale); // its idle animation, standing on feet; scale: times its sprite's own
void DrawPassiveIcon(Passive passive, Vector2 corner); // 48 pixels, top left at corner
