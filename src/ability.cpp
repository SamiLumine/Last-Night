#include "../include/ability.hpp"
#include "../include/ui.hpp"
#include "../include/audio.hpp"
#include "../include/vfx.hpp"
#include <algorithm>
#include <iterator>
#include "raymath.h"

// Where an ability hits
enum class AbilityShape {
    AROUND, // a circle around the player
    BEAM,   // a line from the player toward the enemy that lines up the most others, radius long
    TARGET, // a circle on the thickest crowd
    PROJECTILE, // a circle that leaves the player and travels along the ground toward the nearest enemy
    CLONE   // a ghost of the player rushes to the nearest enemy, then hits around itself where it stops
};

// What a hit does besides damage, knockback and slow
enum class AbilityEffect {
    NONE,
    TAUNT,   // pulls toward the knight, the enemies hit deal less damage for a while
    BARRIER, // the cast raises a barrier that absorbs damage
    STUN,     // the enemies hit are frozen for a while
    TIME_STOP // longer than a stun, and the enemy shots in reach vanish
};

// An ability hits its area once, or repeatedly while it lasts
struct Ability {
    const char*     name;
    const char*     description;
    unsigned        heroes;       // who can learn it, HeroBit values
    AbilityShape    shape;
    PlayerAnimState anim;
    Color           color;
    float           manaCost;
    float           cooldown;     // seconds
    float           duration;     // seconds
    float           tickInterval; // seconds between two hits
    float           radius;       // length of a beam
    float           damage;       // ratio of the attack damage
    float           knockback;
    float           slow;         // seconds at reduced speed for the enemies hit
    float           speed;        // a dash of the player, or the travel of a projectile or clone; 0: the player moves freely
    bool            invulnerable;
    AbilityEffect   effect;
    Vfx             vfx;          // drawn instead of the plain circle or line
};

enum class AbilityIcon {
    DASH,
    WIND_SLASH,
    PHANTOM_DANCE,
    IAIDO,
    BEAM,
    FIRE_RAIN,
    FROST_NOVA,
    PIERCING_ARROW,
    ARROW_RAIN,
    CHARGE,
    TAUNT,
    RAMPART,
    POMMEL_STRIKE,
    TIME_STOP
};

static const AbilityIcon ICONS[] = { AbilityIcon::DASH, AbilityIcon::WIND_SLASH, AbilityIcon::PHANTOM_DANCE, AbilityIcon::IAIDO,
                                     AbilityIcon::BEAM, AbilityIcon::FIRE_RAIN, AbilityIcon::FROST_NOVA,
                                     AbilityIcon::PIERCING_ARROW, AbilityIcon::ARROW_RAIN,
                                     AbilityIcon::CHARGE, AbilityIcon::TAUNT, AbilityIcon::RAMPART, AbilityIcon::POMMEL_STRIKE,
                                     AbilityIcon::TIME_STOP };

static constexpr unsigned SWORDSMAN = HeroBit(Hero::SWORDSMAN);
static constexpr unsigned WIZARD = HeroBit(Hero::WIZARD);
static constexpr unsigned ARCHER = HeroBit(Hero::ARCHER);
static constexpr unsigned KNIGHT = HeroBit(Hero::KNIGHT);

// name, description, heroes, shape, animation, color, mana, cooldown, duration, tick, radius, damage, knockback, slow, speed, invulnerable, effect, vfx
static constexpr AbilityEffect NONE = AbilityEffect::NONE;
static constexpr Vfx NO_VFX = Vfx::NONE;
static constexpr Ability ABILITIES[] = {
    { "Dash",        "Rush forward, untouchable",         ARCHER,             AbilityShape::AROUND, PlayerAnimState::DASH,    SKYBLUE,                 20.0f, 4.0f,  0.30f, 0.10f, 100.0f, 0.8f, 300.0f,  0.0f, 1100.0f, true,  NONE, Vfx::SPEED_LINES },
    { "Wind Slash",  "A tornado through the crowd",       SWORDSMAN,          AbilityShape::PROJECTILE, PlayerAnimState::ATTACK2, Color{ 170, 220, 235, 255 }, 30.0f, 6.0f, 1.20f, 0.20f, 70.0f, 1.0f, 250.0f, 0.0f, 450.0f, false, NONE, Vfx::TORNADO },
    { "Phantom Dance", "A ghost blade dances on a foe",   SWORDSMAN,          AbilityShape::CLONE,  PlayerAnimState::ATTACK3, Color{ 140, 150, 255, 255 }, 40.0f, 9.0f,  1.60f, 0.15f, 130.0f, 0.6f, 100.0f,  0.0f, 1400.0f, false, NONE, Vfx::BLADE_DANCE },
    { "Iaido",       "One draw, one cut through the line", SWORDSMAN,         AbilityShape::BEAM,   PlayerAnimState::ATTACK1, Color{ 235, 235, 255, 255 }, 30.0f, 7.0f,  0.30f, 1.00f, 450.0f, 3.0f, 200.0f,  0.0f, 1000.0f, true,  NONE, Vfx::QUICKDRAW },
    { "Arcane Ray",  "A ray through every enemy in line", WIZARD,             AbilityShape::BEAM,   PlayerAnimState::ATTACK3, Color{ 230, 90, 255, 255 },  30.0f, 6.0f,  0.60f, 0.20f, 700.0f, 1.2f, 150.0f,  0.0f, 0.0f,    false, NONE, Vfx::ARCANE_BEAM },
    { "Fire Rain",   "Burns the thickest crowd",          WIZARD,             AbilityShape::TARGET, PlayerAnimState::ATTACK2, Color{ 255, 100, 40, 255 },  40.0f, 9.0f,  1.50f, 0.30f, 150.0f, 0.9f, 0.0f,    0.0f, 0.0f,    false, NONE, Vfx::METEOR },
    { "Frost Nova",  "Pushes back and slows all around",  WIZARD,             AbilityShape::AROUND, PlayerAnimState::LANDING, Color{ 140, 200, 255, 255 }, 30.0f, 10.0f, 0.40f, 1.00f, 280.0f, 0.6f, 900.0f,  3.0f, 0.0f,    false, NONE, Vfx::FROST_NOVA },
    { "Piercing Arrow", "Pierces every enemy in line",         ARCHER,  AbilityShape::BEAM,   PlayerAnimState::ATTACK2, Color{ 190, 230, 110, 255 }, 25.0f, 5.0f,  0.30f, 1.00f, 900.0f, 3.0f, 300.0f,  0.0f, 0.0f,    false, NONE, Vfx::ARROW },
    { "Arrow Rain",  "Arrows over the thickest crowd",    ARCHER,             AbilityShape::TARGET, PlayerAnimState::ATTACK3, Color{ 235, 200, 120, 255 }, 40.0f, 9.0f,  1.50f, 0.25f, 170.0f, 0.8f, 0.0f,    0.0f, 0.0f,    false, NONE, Vfx::ARROW },
    { "Charge",      "Rush forward, sword first",         KNIGHT,             AbilityShape::AROUND, PlayerAnimState::DASH,    Color{ 210, 170, 100, 255 }, 20.0f, 5.0f,  0.35f, 0.10f, 120.0f, 1.0f, 600.0f,  0.0f, 1000.0f, true,  NONE, Vfx::SPEED_LINES },
    { "Taunt",       "Pulls, weakens, heals per foe",     KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK2, Color{ 230, 70, 60, 255 },   30.0f, 12.0f, 0.40f, 1.00f, 420.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::TAUNT, Vfx::ROAR },
    { "Rampart",     "A barrier that absorbs damage",     KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK3, Color{ 255, 210, 90, 255 },  30.0f, 14.0f, 0.30f, 1.00f, 150.0f, 0.5f, 500.0f,  0.0f, 0.0f,    false, AbilityEffect::BARRIER, Vfx::GROUND_SLAM },
    { "Pommel Strike", "Stuns every enemy in front",      KNIGHT,             AbilityShape::BEAM,   PlayerAnimState::ATTACK2, Color{ 180, 195, 215, 255 }, 25.0f, 7.0f,  0.30f, 1.00f, 260.0f, 2.5f, 400.0f,  0.0f, 0.0f,    false, AbilityEffect::STUN, Vfx::THRUST },
    { "Time Stop",   "Freezes foes and shots around",     WIZARD,             AbilityShape::AROUND, PlayerAnimState::ATTACK1, Color{ 245, 215, 120, 255 }, 35.0f, 14.0f, 0.40f, 1.00f, 320.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::TIME_STOP, Vfx::TIME_STOP },
};
static const int ABILITY_COUNT = (int)std::size(ABILITIES);
static const int ARCANE_RAY = 4;
static_assert(ABILITIES[ARCANE_RAY].heroes == WIZARD && ABILITIES[ARCANE_RAY].shape == AbilityShape::BEAM, "ARCANE_RAY must point to the wizard's ray");
static_assert(std::size(ICONS) == std::size(ABILITIES), "one icon per ability");

static constexpr int CountAbilities(unsigned hero)
{
    int count = 0;
    for (const Ability& ability : ABILITIES) count += (ability.heroes & hero) != 0;
    return count;
}
static_assert(CountAbilities(SWORDSMAN) >= UPGRADE_CHOICES && CountAbilities(WIZARD) >= UPGRADE_CHOICES && CountAbilities(ARCHER) >= UPGRADE_CHOICES && CountAbilities(KNIGHT) >= UPGRADE_CHOICES,
              "not enough abilities to choose from");

// Physical keys: A, Z and E on an AZERTY keyboard
static const int  SLOT_KEYS[ABILITY_SLOTS]   = { KEY_Q, KEY_W, KEY_E };
static const char* SLOT_LABELS[ABILITY_SLOTS] = { "A", "Z", "E" };

// Drawn in a square of the given size centered on center. Triangles are counterclockwise, as Raylib requires.
static void DrawAbilityIcon(int ability, Vector2 center, float size, bool enabled)
{
    Color color = enabled ? ABILITIES[ability].color : DARKGRAY;
    auto at = [&](float px, float py) { return Vector2{ center.x + (px - 0.5f) * size, center.y + (py - 0.5f) * size }; };

    switch (ICONS[ability]) {
        case AbilityIcon::DASH:
            DrawLineEx(at(0.10f, 0.30f), at(0.55f, 0.30f), size * 0.07f, color);
            DrawLineEx(at(0.05f, 0.50f), at(0.55f, 0.50f), size * 0.07f, color);
            DrawLineEx(at(0.10f, 0.70f), at(0.55f, 0.70f), size * 0.07f, color);
            DrawTriangle(at(0.55f, 0.15f), at(0.55f, 0.85f), at(0.95f, 0.50f), color);
            break;
        case AbilityIcon::WIND_SLASH: // a funnel of wind, wide at the top
            for (int i = 0; i < 4; i++) {
                float half = 0.40f - 0.09f * i;
                float x = 0.50f + 0.04f * (i % 2 == 0 ? 1.0f : -1.0f);
                DrawLineEx(at(x - half, 0.18f + 0.20f * i), at(x + half, 0.18f + 0.20f * i), size * 0.08f, color);
            }
            break;
        case AbilityIcon::PHANTOM_DANCE: // crossed blades, and their faded ghost
            DrawLineEx(at(0.30f, 0.15f), at(0.95f, 0.80f), size * 0.07f, Fade(color, 0.4f));
            DrawLineEx(at(0.95f, 0.15f), at(0.30f, 0.80f), size * 0.07f, Fade(color, 0.4f));
            DrawLineEx(at(0.05f, 0.20f), at(0.70f, 0.85f), size * 0.08f, color);
            DrawLineEx(at(0.70f, 0.20f), at(0.05f, 0.85f), size * 0.08f, color);
            break;
        case AbilityIcon::IAIDO: // one long cut, with its flash
            DrawLineEx(at(0.05f, 0.75f), at(0.95f, 0.25f), size * 0.05f, color);
            DrawLineEx(at(0.25f, 0.64f), at(0.75f, 0.36f), size * 0.12f, color);
            DrawCircleV(at(0.50f, 0.50f), size * 0.07f, Fade(WHITE, enabled ? 1.0f : 0.3f));
            break;
        case AbilityIcon::BEAM:
            DrawLineEx(at(0.10f, 0.85f), at(0.95f, 0.15f), size * 0.16f, color);
            DrawLineEx(at(0.10f, 0.85f), at(0.95f, 0.15f), size * 0.05f, Fade(WHITE, enabled ? 1.0f : 0.3f));
            DrawCircleV(at(0.12f, 0.83f), size * 0.13f, color);
            break;
        case AbilityIcon::FIRE_RAIN:
            for (int i = 0; i < 3; i++) {
                float x = 0.25f + 0.25f * i;
                float y = i == 1 ? 0.15f : 0.30f;
                DrawLineEx(at(x + 0.10f, y), at(x, y + 0.45f), size * 0.06f, color);
                DrawCircleV(at(x, y + 0.50f), size * 0.09f, color);
            }
            break;
        case AbilityIcon::PIERCING_ARROW:
            DrawLineEx(at(0.12f, 0.88f), at(0.80f, 0.20f), size * 0.07f, color);
            DrawTriangle(at(0.92f, 0.08f), at(0.62f, 0.22f), at(0.78f, 0.38f), color);
            DrawLineEx(at(0.10f, 0.74f), at(0.26f, 0.90f), size * 0.07f, color); // fletching
            break;
        case AbilityIcon::ARROW_RAIN:
            for (int i = 0; i < 3; i++) {
                float x = 0.22f + 0.28f * i;
                float y = i == 1 ? 0.10f : 0.25f;
                DrawLineEx(at(x, y), at(x, y + 0.45f), size * 0.06f, color);
                DrawTriangle(at(x, y + 0.62f), at(x + 0.09f, y + 0.45f), at(x - 0.09f, y + 0.45f), color);
            }
            break;
        case AbilityIcon::CHARGE: // a sword thrust forward, with speed lines
            DrawLineEx(at(0.05f, 0.30f), at(0.30f, 0.30f), size * 0.06f, color);
            DrawLineEx(at(0.05f, 0.70f), at(0.30f, 0.70f), size * 0.06f, color);
            DrawLineEx(at(0.30f, 0.50f), at(0.85f, 0.50f), size * 0.10f, color);  // blade
            DrawTriangle(at(0.85f, 0.43f), at(0.85f, 0.57f), at(0.97f, 0.50f), color);
            DrawLineEx(at(0.32f, 0.28f), at(0.32f, 0.72f), size * 0.08f, color);  // guard
            DrawLineEx(at(0.12f, 0.50f), at(0.32f, 0.50f), size * 0.08f, color);  // grip
            break;
        case AbilityIcon::TAUNT: // arrows pointing inward
            for (int i = 0; i < 2; i++) {
                float side = i == 0 ? 1.0f : -1.0f;
                DrawLineEx(at(0.50f - 0.42f * side, 0.50f), at(0.50f - 0.18f * side, 0.50f), size * 0.08f, color);
            }
            DrawTriangle(at(0.30f, 0.32f), at(0.30f, 0.68f), at(0.42f, 0.50f), color);
            DrawTriangle(at(0.70f, 0.68f), at(0.70f, 0.32f), at(0.58f, 0.50f), color);
            DrawRing(at(0.50f, 0.50f), size * 0.40f, size * 0.46f, 0.0f, 360.0f, 32, color);
            break;
        case AbilityIcon::RAMPART: // a crenellated wall
            DrawRectangleV(at(0.12f, 0.40f), { size * 0.76f, size * 0.48f }, color);
            for (int i = 0; i < 3; i++) DrawRectangleV(at(0.12f + 0.29f * i, 0.18f), { size * 0.18f, size * 0.24f }, color);
            break;
        case AbilityIcon::POMMEL_STRIKE: // a sword hilt, pommel first, with stars
            DrawLineEx(at(0.36f, 0.05f), at(0.36f, 0.45f), size * 0.08f, color);  // blade stub
            DrawLineEx(at(0.12f, 0.48f), at(0.60f, 0.48f), size * 0.09f, color);  // guard
            DrawLineEx(at(0.36f, 0.48f), at(0.36f, 0.78f), size * 0.10f, color);  // grip
            DrawCircleV(at(0.36f, 0.85f), size * 0.10f, color);                  // pommel
            DrawPoly(at(0.80f, 0.25f), 5, size * 0.11f, 0.0f, enabled ? YELLOW : DARKGRAY);
            DrawPoly(at(0.78f, 0.62f), 5, size * 0.09f, 36.0f, enabled ? YELLOW : DARKGRAY);
            break;
        case AbilityIcon::TIME_STOP: // a clock face, its hands stopped
            DrawRing(at(0.50f, 0.50f), size * 0.36f, size * 0.44f, 0.0f, 360.0f, 32, color);
            for (int i = 0; i < 4; i++) DrawCircleV(at(0.50f + 0.28f * cosf(i * PI / 2.0f), 0.50f + 0.28f * sinf(i * PI / 2.0f)), size * 0.04f, color);
            DrawLineEx(at(0.50f, 0.50f), at(0.50f, 0.24f), size * 0.07f, color);
            DrawLineEx(at(0.50f, 0.50f), at(0.68f, 0.58f), size * 0.07f, color);
            break;
        case AbilityIcon::FROST_NOVA:
            for (int i = 0; i < 3; i++) {
                float angle = i * PI / 3.0f;
                Vector2 d = { cosf(angle) * 0.42f, sinf(angle) * 0.42f };
                DrawLineEx(at(0.50f - d.x, 0.50f - d.y), at(0.50f + d.x, 0.50f + d.y), size * 0.08f, color);
            }
            DrawCircleV(at(0.50f, 0.50f), size * 0.12f, color);
            break;
    }
}

static Vector2 Center(const Player& player)
{
    Rectangle hitbox = player.getHitbox();
    return { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };
}

bool HasAbility(const Abilities& abilities)
{
    return std::any_of(std::begin(abilities.slots), std::end(abilities.slots), [](const AbilitySlot& s) { return s.ability != NO_ABILITY; });
}

static Vector2 BeamEnd(Vector2 origin, Vector2 target, float length)
{
    return Vector2Add(origin, Vector2Scale(Vector2Normalize(Vector2Subtract(target, origin)), length));
}

static Vector2 BeamEnd(const Abilities& abilities, const Ability& ability)
{
    return BeamEnd(abilities.origin, abilities.target, ability.radius);
}

// The enemy in reach where the ability hits the most: a line toward it, or a zone on it. Ties go to the nearest.
// A held arrow keeps the aim on its side. Without an enemy, a point ahead of the player.
static Vector2 AimPoint(const EnemyPool& enemies, const Ability& ability, Vector2 origin, bool left, bool sideHeld)
{
    Vector2 aim = { origin.x + (left ? -300.0f : 300.0f), origin.y };
    int most = 0;
    float nearest = ATTACK_RANGE;

    for (const Enemy& candidate : enemies.enemies) {
        float distance = Vector2Distance(origin, candidate.position);
        if (!candidate.active || distance >= ATTACK_RANGE) continue;
        if (sideHeld && (candidate.position.x < origin.x) != left) continue;

        int count = 0; // other shapes only need a direction: the nearest wins
        if (ability.shape == AbilityShape::BEAM || ability.shape == AbilityShape::TARGET) {
            Vector2 end = BeamEnd(origin, candidate.position, ability.radius);
            for (const Enemy& other : enemies.enemies) {
                if (!other.active) continue;
                count += ability.shape == AbilityShape::BEAM
                    ? CheckCollisionCircleLine(other.position, other.radius + ABILITY_BEAM_WIDTH / 2.0f, origin, end)
                    : CheckCollisionCircles(candidate.position, ability.radius, other.position, other.radius);
            }
        }
        if (count > most || (count == most && distance < nearest)) {
            most = count;
            nearest = distance;
            aim = candidate.position;
        }
    }
    return aim;
}

static bool InArea(const Abilities& abilities, const Ability& ability, Vector2 playerCenter, Vector2 position, float radius)
{
    switch (ability.shape) {
        case AbilityShape::BEAM:   return CheckCollisionCircleLine(position, radius + ABILITY_BEAM_WIDTH / 2.0f, abilities.origin, BeamEnd(abilities, ability));
        case AbilityShape::TARGET: return CheckCollisionCircles(abilities.target, ability.radius, position, radius);
        case AbilityShape::PROJECTILE:
        case AbilityShape::CLONE:  return CheckCollisionCircles(abilities.effect, ability.radius, position, radius);
        case AbilityShape::AROUND: break;
    }
    return CheckCollisionCircles(playerCenter, ability.radius, position, radius);
}

static const Color CLONE_TINT = { 190, 210, 255, 255 };

// A tornado or a clone goes on alone: the hero only throws it
static bool Leaves(const Ability& ability) { return ability.shape == AbilityShape::PROJECTILE || ability.shape == AbilityShape::CLONE; }

bool AbilityHoldsAttack(const Abilities& abilities)
{
    if (abilities.casting == NO_ABILITY) return false;
    const Ability& ability = ABILITIES[abilities.casting];
    return !Leaves(ability) || ability.duration - abilities.castTimer < ABILITY_THROW_TIME;
}

static void Cast(Abilities& abilities, AbilitySlot& slot, Player& player, const EnemyPool& enemies)
{
    const Ability& ability = ABILITIES[slot.ability];

    int resonance = player.getResonance();
    player.SpendMana(ability.manaCost);
    abilities.overloaded = player.getCharacter().passive == Passive::ARCANE_MASTERY && player.getResonance() > resonance;
    slot.cooldown = ability.cooldown * player.getStats().abilityCooldown;

    abilities.casting = slot.ability;
    abilities.shown = slot.ability;
    abilities.shownTime = 0.0f;
    abilities.castingLevel = slot.level;
    abilities.castTimer = ability.duration;
    abilities.tickTimer = 0.0f;

    // The held arrow wins over the facing, which an attack animation may have turned toward its target
    bool left = player.isFacingLeft();
    bool sideHeld = IsKeyDown(KEY_LEFT) != IsKeyDown(KEY_RIGHT);
    if (sideHeld) left = IsKeyDown(KEY_LEFT);

    abilities.origin = Center(player);
    abilities.target = AimPoint(enemies, ability, abilities.origin, left, sideHeld);
    if (ability.shape != AbilityShape::AROUND) left = abilities.target.x < abilities.origin.x; // aimed spells face their target
    abilities.effect = abilities.origin;
    abilities.arrival = -1.0f;

    PlaySfx(Sfx::SPELL);
    player.PlayAction(ability.anim, left, Leaves(ability) ? std::min(ability.duration, ABILITY_THROW_TIME) : ability.duration);
    if (ability.speed > 0.0f && !Leaves(ability)) player.Dash(ability.speed, ability.duration);
    if (ability.invulnerable) player.MakeInvulnerable(ability.duration);
    if (ability.effect == AbilityEffect::BARRIER) player.RaiseBarrier(RAMPART_BARRIER * player.getStats().maxHealth, RAMPART_TIME);
}

void AbilitiesUpdate(Abilities& abilities, Combat& combat, EnemyPool& enemies, Player& player, float dt)
{
    abilities.shownTime += dt;

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        AbilitySlot& slot = abilities.slots[i];
        slot.cooldown = std::max(0.0f, slot.cooldown - dt);

        bool ready = slot.ability != NO_ABILITY && slot.cooldown <= 0.0f && abilities.casting == NO_ABILITY;
        if (ready && IsKeyPressed(SLOT_KEYS[i]) && player.getStats().currentMana >= ABILITIES[slot.ability].manaCost) Cast(abilities, slot, player, enemies);
    }

    if (abilities.casting == NO_ABILITY) return;

    const Ability& ability = ABILITIES[abilities.casting];
    const float elapsed = ability.duration - abilities.castTimer;

    if (ability.shape == AbilityShape::PROJECTILE) { // along the ground, toward the side of the target
        float direction = abilities.target.x < abilities.origin.x ? -1.0f : 1.0f;
        abilities.effect.x = abilities.origin.x + direction * ability.speed * elapsed;
    }
    if (ability.shape == AbilityShape::CLONE && abilities.arrival < 0.0f) { // rushes until it reaches its target or touches an enemy
        abilities.effect = Vector2MoveTowards(abilities.effect, abilities.target, ability.speed * dt);
        bool contact = Vector2Equals(abilities.effect, abilities.target) != 0;
        for (const Enemy& enemy : enemies.enemies) {
            if (enemy.active && CheckCollisionCircles(abilities.effect, CLONE_REACH, enemy.position, enemy.radius)) contact = true;
        }
        if (contact) abilities.arrival = elapsed;
    }
    const bool hits = ability.shape != AbilityShape::CLONE || abilities.arrival >= 0.0f; // the clone only strikes once there

    if (hits && abilities.tickTimer <= 0.0f) {
        abilities.tickTimer += ability.tickInterval;

        Vector2 playerCenter = Center(player);
        Vector2 center = ability.shape == AbilityShape::TARGET ? abilities.target : Leaves(ability) ? abilities.effect : playerCenter; // pushed away from it
        const Stats stats = player.getStats();
        float base = ability.effect == AbilityEffect::TAUNT ? EffectiveHealth(stats) : stats.attackDamage; // the taunt hits as hard as the knight holds
        float damage = base * ability.damage * (1.0f + ABILITY_LEVEL_BONUS * (abilities.castingLevel - 1));
        if (player.getCharacter().passive == Passive::ARCANE_MASTERY) damage *= ARCANE_MASTERY_SPELLS;
        int pulled = 0, hit = 0;

        for (Enemy& enemy : enemies.enemies) {
            if (!enemy.active || !InArea(abilities, ability, playerCenter, enemy.position, enemy.radius)) continue;

            enemy.knockback = (enemy.position.x < center.x ? -ability.knockback : ability.knockback) * enemy.stagger;
            enemy.slow = std::max(enemy.slow, ability.slow);
            if (ability.effect == AbilityEffect::TAUNT) { // a push that covers most of the gap: about speed / damping pixels
                enemy.knockback = (center.x - enemy.position.x) * TAUNT_PULL * KNOCKBACK_DAMPING * enemy.stagger;
                enemy.weaken = TAUNT_WEAKEN_TIME;
                pulled++;
            }
            if (ability.effect == AbilityEffect::STUN) enemy.stun = std::max(enemy.stun, POMMEL_STRIKE_STUN * enemy.stagger);
            if (ability.effect == AbilityEffect::TIME_STOP) enemy.stun = std::max(enemy.stun, TIME_STOP_STUN * enemy.stagger);
            DamageEnemy(combat, player, enemy, damage, abilities.overloaded);
            hit++;
        }
        player.HealShown(std::min(pulled, TAUNT_HEAL_ENEMIES) * TAUNT_HEAL * stats.maxHealth, HealSource::TAUNT);
        if (ability.effect == AbilityEffect::TIME_STOP) {
            for (EnemyShot& shot : enemies.shots)
                if (shot.active && InArea(abilities, ability, playerCenter, shot.position, ENEMY_SHOT_RADIUS)) shot.active = false;
        }
        // Arcane Ward: the more a spell hits on its first tick, the thicker. Each tick would refill it endlessly.
        if (player.getCharacter().passive == Passive::ARCANE_MASTERY && hit > 0 && elapsed <= 0.0f)
            player.AddBarrier(hit * ARCANE_WARD_PER_HIT * player.getLevel(), ARCANE_WARD_MAX * stats.maxHealth, ARCANE_WARD_TIME);
    }

    if (hits) abilities.tickTimer -= dt;
    abilities.castTimer -= dt;
    if (abilities.castTimer <= 0.0f) abilities.casting = NO_ABILITY;
}

// Drawing of the effects, in pixels and seconds
static const float ABILITY_VFX_MAX_SCALE = 4.0f;  // an effect around the hero grows with the radius, up to this
static const float DASH_LINES_SCALE      = 2.5f;
static const float ARROW_VFX_SCALE       = 2.5f;
static const float METEOR_DELAY          = 0.25f; // between two meteors
static const float METEOR_SPEEDUP        = 1.5f;  // a meteor plays faster than its sheet, to fit three in the rain
static const int   RAIN_ARROWS           = 7;
static const float RAIN_FALL_TIME        = 0.35f;
static const float RAIN_HEIGHT           = 300.0f;

void AbilitiesDraw(const Abilities& abilities, const Player& player)
{
    if (abilities.shown == NO_ABILITY) return;

    const Ability& ability = ABILITIES[abilities.shown];
    const float t = abilities.shownTime;
    const bool casting = abilities.casting == abilities.shown;
    const float progress = std::min(1.0f, t / ability.duration);
    const bool left = abilities.target.x < abilities.origin.x;
    const Vector2 center = Center(player);

    // Without an effect, a shape is drawn while it lasts
    if (ability.vfx == Vfx::NONE) {
        if (!casting) return;
        switch (ability.shape) {
            case AbilityShape::BEAM: {
                Vector2 end = BeamEnd(abilities, ability);
                DrawLineEx(abilities.origin, end, ABILITY_BEAM_WIDTH * (1.0f - 0.5f * progress), Fade(ability.color, 0.8f * (1.0f - progress)));
                DrawLineEx(abilities.origin, end, ABILITY_BEAM_WIDTH * 0.25f, Fade(WHITE, 1.0f - progress));
                break;
            }
            case AbilityShape::TARGET: // a lasting zone, pulsing with each hit
                DrawCircleV(abilities.target, ability.radius, Fade(ability.color, 0.15f + 0.2f * abilities.tickTimer / ability.tickInterval));
                DrawRing(abilities.target, ability.radius - 6.0f, ability.radius, 0.0f, 360.0f, 48, Fade(ability.color, 0.9f));
                break;
            default:
                DrawCircleV(center, ability.radius * progress, Fade(ability.color, 0.25f * (1.0f - progress)));
                DrawRing(center, ability.radius * progress - 6.0f, ability.radius * progress, 0.0f, 360.0f, 48, Fade(ability.color, 1.0f - progress));
                break;
        }
        return;
    }

    // An effect plays to its end, even after the last hit
    if (t >= std::max(ability.duration, VfxLength(ability.vfx))) return;
    const Vector2 size = VfxSize(ability.vfx);
    const float fade = std::min(1.0f, abilities.castTimer / ABILITY_FADE_TIME); // a lasting effect fades out at its end

    switch (ability.shape) {
        case AbilityShape::PROJECTILE: // the effect stands on the ground line of the hero
            if (casting) VfxDraw(ability.vfx, { abilities.effect.x, abilities.effect.y - ABILITY_PROJECTILE_LIFT }, t, ABILITY_VFX_SCALE, 0.0f, left, Fade(WHITE, fade), true);
            break;
        case AbilityShape::CLONE:
            if (!casting) break;
            if (abilities.arrival < 0.0f) {
                player.DrawGhost(abilities.effect, PlayerAnimState::DASH, t, left, Fade(CLONE_TINT, 0.7f));
            }
            else { // alternates its two attacks while the blades dance around it
                float dance = t - abilities.arrival;
                PlayerAnimState anim = (int)(dance / CLONE_STRIKE_TIME) % 2 == 0 ? PlayerAnimState::ATTACK1 : PlayerAnimState::ATTACK2;
                player.DrawGhost(abilities.effect, anim, fmodf(dance, CLONE_STRIKE_TIME), left, Fade(CLONE_TINT, 0.7f * fade));
                VfxDraw(ability.vfx, abilities.effect, dance, ABILITY_VFX_SCALE, 0.0f, (int)(dance / CLONE_STRIKE_TIME) % 2 != 0, Fade(WHITE, fade), true);
            }
            break;
        case AbilityShape::BEAM: {
            Vector2 end = BeamEnd(abilities, ability);
            if (ability.vfx == Vfx::ARROW) { // one arrow flies the line during the cast, its trail behind it
                if (t >= ability.duration) break;
                Vector2 tip = Vector2Lerp(abilities.origin, end, progress);
                Vector2 direction = Vector2Normalize(Vector2Subtract(end, abilities.origin));
                DrawLineEx(abilities.origin, tip, 6.0f, Fade(ability.color, 0.7f * (1.0f - progress)));
                Vector2 body = Vector2Subtract(tip, Vector2Scale(direction, size.x * ARROW_VFX_SCALE * 0.4f));
                VfxDraw(ability.vfx, body, t, ARROW_VFX_SCALE, atan2f(direction.y, direction.x) * RAD2DEG, false, WHITE, true);
                break;
            }
            VfxDrawAlong(ability.vfx, abilities.origin, end, ABILITY_BEAM_WIDTH * 2.5f, t, WHITE);
            break;
        }
        case AbilityShape::TARGET:
            if (casting) DrawRing(abilities.target, ability.radius - 3.0f, ability.radius, 0.0f, 360.0f, 48, Fade(ability.color, 0.5f * fade)); // the zone
            if (ability.vfx == Vfx::METEOR) { // three meteors, one after the other, across the zone
                float scale = ability.radius / 75.0f;
                for (int i = 0; i < 3; i++) {
                    float local = (t - i * METEOR_DELAY) * METEOR_SPEEDUP;
                    if (local < 0.0f || local >= VfxLength(ability.vfx)) continue;
                    Vector2 at = { abilities.target.x + (i - 1) * ability.radius * 0.6f, abilities.target.y - VfxGround(ability.vfx) * scale }; // the impact on the zone's height
                    VfxDraw(ability.vfx, at, local, scale, 0.0f, i == 1, WHITE, false);
                }
            }
            else if (casting) { // arrows falling on the zone while it lasts, pointing down
                for (int i = 0; i < RAIN_ARROWS; i++) {
                    float phase = fmodf(t + i * 0.137f, RAIN_FALL_TIME) / RAIN_FALL_TIME;
                    float x = abilities.target.x + (fmodf(i * 0.37f, 1.0f) - 0.5f) * 1.8f * ability.radius;
                    float y = abilities.target.y + ability.radius * 0.3f - RAIN_HEIGHT * (1.0f - phase);
                    VfxDraw(ability.vfx, { x, y }, t, ARROW_VFX_SCALE, 90.0f, false, Fade(WHITE, fade), true);
                }
            }
            break;
        case AbilityShape::AROUND: {
            if (ability.speed > 0.0f) { // a dash: lines streaming behind the hero while it lasts
                if (t >= ability.duration) break;
                bool facing = player.isFacingLeft();
                VfxDraw(ability.vfx, { center.x + (facing ? 40.0f : -40.0f), center.y }, t, DASH_LINES_SCALE, 0.0f, facing, WHITE, true);
                break;
            }
            // Grows with the radius; a ground effect stands on the hero's feet
            float scale = std::min(ABILITY_VFX_MAX_SCALE, 2.0f * ability.radius / size.x);
            Rectangle box = player.getHitbox();
            Vector2 at = VfxGround(ability.vfx) > 0.0f ? Vector2{ center.x, box.y + box.height - VfxGround(ability.vfx) * scale } : center;
            VfxDraw(ability.vfx, at, t, scale, 0.0f, false, WHITE, false);
            break;
        }
    }
}

// An empty slot, until an ability is learned there
static void DrawPadlock(Vector2 center)
{
    DrawRing({ center.x, center.y - 6.0f }, 7.0f, 10.0f, 180.0f, 360.0f, 16, GRAY);
    DrawRectangleRec({ center.x - 13.0f, center.y - 6.0f, 26.0f, 20.0f }, GRAY);
    DrawCircleV({ center.x, center.y + 2.0f }, 3.0f, BLACK);
}

void AbilitiesDrawHud(const Abilities& abilities, const Stats& stats)
{
    const float size = 64.0f;
    const float gap = 10.0f;
    const float width = ABILITY_SLOTS * size + (ABILITY_SLOTS - 1) * gap;
    const float x0 = (GetScreenWidth() - width) / 2.0f;
    const float y = GetScreenHeight() - size - 14.0f;

    const Rectangle mana = { x0, y - 24.0f, width, 16.0f };
    DrawRectangleRec(mana, Fade(BLACK, 0.6f));
    DrawRectangleRec({ mana.x, mana.y, mana.width * stats.currentMana / stats.maxMana, mana.height }, BLUE);
    DrawRectangleLinesEx(mana, 2.0f, WHITE);

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        const AbilitySlot& slot = abilities.slots[i];
        Rectangle box = { x0 + i * (size + gap), y, size, size };

        DrawRectangleRec(box, Fade(BLACK, 0.6f));

        if (slot.ability != NO_ABILITY) {
            const Ability& ability = ABILITIES[slot.ability];
            bool affordable = stats.currentMana >= ability.manaCost;

            DrawAbilityIcon(slot.ability, { box.x + size / 2.0f, box.y + 30.0f }, 34.0f, affordable);
            DrawText(TextFormat("%d", slot.level), (int)box.x + 48, (int)box.y + 2, 20, WHITE);
            // A long name loses the space between its letters, the font keeps its size to stay sharp
            float spacing = MeasureText(ability.name, 10) > size - 2.0f ? 0.0f : 1.0f;
            float nameWidth = MeasureTextEx(GetFontDefault(), ability.name, 10.0f, spacing).x;
            DrawTextEx(GetFontDefault(), ability.name, { floorf(box.x + (size - nameWidth) / 2.0f), box.y + 51.0f }, 10.0f, spacing, WHITE);

            float ratio = slot.cooldown / (ability.cooldown * stats.abilityCooldown);
            DrawRectangleRec({ box.x, box.y, size, size * std::min(1.0f, ratio) }, Fade(BLACK, 0.7f));
        }
        else {
            DrawPadlock({ box.x + size / 2.0f, box.y + 32.0f });
        }

        DrawRectangleLinesEx(box, 2.0f, WHITE);
        DrawText(SLOT_LABELS[i], (int)box.x + 6, (int)box.y + 2, 20, GOLD);
    }
}

void RollAbilities(Run& run, Hero hero)
{
    int available[ABILITY_COUNT];
    int count = 0;
    for (int i = 0; i < ABILITY_COUNT; i++) {
        if (ABILITIES[i].heroes & HeroBit(hero)) available[count++] = i;
    }

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        std::swap(available[i], available[GetRandomValue(i, count - 1)]);
        run.choices[i] = available[i];
    }
}

static const AbilitySlot* FindAbility(const Abilities& abilities, int ability)
{
    const AbilitySlot* slot = std::find_if(std::begin(abilities.slots), std::end(abilities.slots), [=](const AbilitySlot& s) { return s.ability == ability; });
    return slot == std::end(abilities.slots) ? nullptr : slot;
}

void ReplaceAbility(Abilities& abilities, int slot, int ability)
{
    abilities.slots[slot] = { ability, 1, 0.0f };
}

// The wizard's bolts are weak: without a spell he would wait until level 10 to clear a crowd
void LearnStartingAbility(Abilities& abilities, Hero hero)
{
    if (hero == Hero::WIZARD) LearnAbility(abilities, ARCANE_RAY);
}

bool LearnAbility(Abilities& abilities, int ability)
{
    for (AbilitySlot& slot : abilities.slots) {
        if (slot.ability != ability) continue;
        slot.level++;
        return true;
    }

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        if (abilities.slots[i].ability != NO_ABILITY) continue;
        ReplaceAbility(abilities, i, ability);
        return true;
    }

    return false;
}

// The card of choice i, once its intro has started
static bool MenuBox(int i, int ability, float time, Rectangle& box)
{
    box = { (GetScreenWidth() - 640.0f) / 2.0f, 280.0f + i * 100.0f, 640.0f, 80.0f };
    if (!CardIntro(box, i, time)) return false;

    DrawRectangleRec(box, Fade(DARKPURPLE, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, WHITE);
    DrawAbilityIcon(ability, { box.x + 44.0f, box.y + 40.0f }, 52.0f, true);
    return true;
}

void DrawAbilityMenu(const Run& run, const Abilities& abilities, float time)
{
    DrawMenuTitle("NEW ABILITY", 190.0f, 50.0f, GOLD, time, true);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        const Ability& ability = ABILITIES[run.choices[i]];
        const AbilitySlot* owned = FindAbility(abilities, run.choices[i]);
        Rectangle box;
        if (!MenuBox(i, run.choices[i], time, box)) continue;

        const char* title = owned ? TextFormat("[%d]  %s  level %d -> %d", i + 1, ability.name, owned->level, owned->level + 1) : TextFormat("[%d]  %s  (new)", i + 1, ability.name);
        DrawText(title, (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(TextFormat("%s - %.0f mana, %.0f s", ability.description, ability.manaCost, ability.cooldown), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }
}

void DrawReplaceMenu(const Run& run, const Abilities& abilities, float time)
{
    DrawMenuTitle(TextFormat("Replace with %s?", ABILITIES[run.pendingAbility].name), 190.0f, 50.0f, GOLD, time, false);

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        const Ability& ability = ABILITIES[abilities.slots[i].ability];
        Rectangle box;
        if (!MenuBox(i, abilities.slots[i].ability, time, box)) continue;

        DrawText(TextFormat("[%d]  %s  level %d", i + 1, ability.name, abilities.slots[i].level), (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(ability.description, (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }

    DrawText("[4]  Go back", (GetScreenWidth() - MeasureText("[4]  Go back", 30)) / 2, 590, 30, WHITE);
}

const char* AbilityName(int ability)
{
    return ABILITIES[ability].name;
}
