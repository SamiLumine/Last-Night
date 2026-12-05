#include "../include/ability.hpp"
#include "../include/audio.hpp"
#include <algorithm>
#include <iterator>
#include "raymath.h"

// Where an ability hits
enum class AbilityShape {
    AROUND, // a circle around the player
    BEAM,   // a line from the player toward the nearest enemy, radius long
    TARGET  // a circle on the nearest enemy
};

// What a hit does besides damage, knockback and slow
enum class AbilityEffect {
    NONE,
    TAUNT,   // pulls toward the knight, the enemies hit deal less damage for a while
    BARRIER, // the cast raises a barrier that absorbs damage
    STUN     // the enemies hit are frozen for a while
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
    float           dashSpeed;    // 0: the player moves freely
    bool            invulnerable;
    AbilityEffect   effect;
};

enum class AbilityIcon {
    DASH,
    WHIRLWIND,
    FLURRY,
    SHOCKWAVE,
    BEAM,
    FIRE_RAIN,
    FROST_NOVA,
    PIERCING_ARROW,
    ARROW_RAIN,
    CHARGE,
    TAUNT,
    RAMPART,
    SHIELD_BASH
};

static const AbilityIcon ICONS[] = { AbilityIcon::DASH, AbilityIcon::WHIRLWIND, AbilityIcon::FLURRY, AbilityIcon::SHOCKWAVE,
                                     AbilityIcon::BEAM, AbilityIcon::FIRE_RAIN, AbilityIcon::FROST_NOVA,
                                     AbilityIcon::PIERCING_ARROW, AbilityIcon::ARROW_RAIN,
                                     AbilityIcon::CHARGE, AbilityIcon::TAUNT, AbilityIcon::RAMPART, AbilityIcon::SHIELD_BASH };

static constexpr unsigned SWORDSMAN = HeroBit(Hero::SWORDSMAN);
static constexpr unsigned WIZARD = HeroBit(Hero::WIZARD);
static constexpr unsigned ARCHER = HeroBit(Hero::ARCHER);
static constexpr unsigned KNIGHT = HeroBit(Hero::KNIGHT);

// name, description, heroes, shape, animation, color, mana, cooldown, duration, tick, radius, damage, knockback, slow, dash speed, invulnerable, effect
static constexpr AbilityEffect NONE = AbilityEffect::NONE;
static constexpr Ability ABILITIES[] = {
    { "Dash",        "Rush forward, untouchable",         SWORDSMAN | WIZARD | ARCHER, AbilityShape::AROUND, PlayerAnimState::DASH,    SKYBLUE,                 20.0f, 4.0f,  0.30f, 0.10f, 100.0f, 0.8f, 300.0f,  0.0f, 1100.0f, true,  NONE },
    { "Whirlwind",   "One heavy blow all around",         SWORDSMAN,          AbilityShape::AROUND, PlayerAnimState::ATTACK2, ORANGE,                  30.0f, 5.0f,  0.35f, 1.00f, 210.0f, 2.0f, 700.0f,  0.0f, 0.0f,    false, NONE },
    { "Flurry",      "A storm of blows",                  SWORDSMAN,          AbilityShape::AROUND, PlayerAnimState::ATTACK3, GOLD,                    40.0f, 8.0f,  1.00f, 0.16f, 160.0f, 0.8f, 150.0f,  0.0f, 0.0f,    false, NONE },
    { "Shockwave",   "Pushes everything far away",        SWORDSMAN,          AbilityShape::AROUND, PlayerAnimState::LANDING, VIOLET,                  30.0f, 10.0f, 0.40f, 1.00f, 340.0f, 0.7f, 2200.0f, 0.0f, 0.0f,    true,  NONE },
    { "Arcane Ray",  "A ray through every enemy in line", WIZARD,             AbilityShape::BEAM,   PlayerAnimState::ATTACK3, Color{ 230, 90, 255, 255 },  30.0f, 6.0f,  0.60f, 0.20f, 700.0f, 1.2f, 150.0f,  0.0f, 0.0f,    false, NONE },
    { "Fire Rain",   "Burns the nearest crowd",           WIZARD,             AbilityShape::TARGET, PlayerAnimState::ATTACK2, Color{ 255, 100, 40, 255 },  40.0f, 9.0f,  1.50f, 0.30f, 150.0f, 0.9f, 0.0f,    0.0f, 0.0f,    false, NONE },
    { "Frost Nova",  "Pushes back and slows all around",  WIZARD,             AbilityShape::AROUND, PlayerAnimState::LANDING, Color{ 140, 200, 255, 255 }, 30.0f, 10.0f, 0.40f, 1.00f, 280.0f, 0.6f, 900.0f,  3.0f, 0.0f,    false, NONE },
    { "Piercing Arrow", "Pierces every enemy in line",         ARCHER,  AbilityShape::BEAM,   PlayerAnimState::ATTACK2, Color{ 190, 230, 110, 255 }, 25.0f, 5.0f,  0.30f, 1.00f, 900.0f, 3.0f, 300.0f,  0.0f, 0.0f,    false, NONE },
    { "Arrow Rain",  "Arrows over the nearest crowd",     ARCHER,             AbilityShape::TARGET, PlayerAnimState::ATTACK3, Color{ 235, 200, 120, 255 }, 40.0f, 9.0f,  1.50f, 0.25f, 170.0f, 0.8f, 0.0f,    0.0f, 0.0f,    false, NONE },
    { "Charge",      "Rush forward behind the shield",    KNIGHT,             AbilityShape::AROUND, PlayerAnimState::DASH,    Color{ 210, 170, 100, 255 }, 20.0f, 5.0f,  0.35f, 0.10f, 120.0f, 1.0f, 600.0f,  0.0f, 1000.0f, true,  NONE },
    { "Taunt",       "Pulls enemies in, they hit softer", KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK2, Color{ 230, 70, 60, 255 },   30.0f, 12.0f, 0.40f, 1.00f, 420.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::TAUNT },
    { "Rampart",     "A barrier that absorbs damage",     KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK3, Color{ 255, 210, 90, 255 },  30.0f, 14.0f, 0.30f, 1.00f, 150.0f, 0.5f, 500.0f,  0.0f, 0.0f,    false, AbilityEffect::BARRIER },
    { "Shield Bash", "Stuns every enemy in front",        KNIGHT,             AbilityShape::BEAM,   PlayerAnimState::ATTACK2, Color{ 180, 195, 215, 255 }, 25.0f, 7.0f,  0.30f, 1.00f, 260.0f, 2.5f, 400.0f,  0.0f, 0.0f,    false, AbilityEffect::STUN },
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
        case AbilityIcon::WHIRLWIND:
            DrawRing(at(0.50f, 0.50f), size * 0.30f, size * 0.40f, 30.0f, 300.0f, 24, color);
            DrawRing(at(0.50f, 0.50f), size * 0.12f, size * 0.20f, 210.0f, 480.0f, 16, color);
            DrawTriangle(at(0.50f, 0.02f), at(0.68f, 0.22f), at(0.80f, 0.04f), color);
            break;
        case AbilityIcon::FLURRY:
            for (int i = 0; i < 3; i++) {
                float y = 0.20f + 0.25f * i;
                DrawLineEx(at(0.15f, y + 0.12f), at(0.85f, y - 0.08f), size * 0.08f, color);
            }
            break;
        case AbilityIcon::SHOCKWAVE:
            DrawCircleV(at(0.50f, 0.50f), size * 0.12f, color);
            DrawRing(at(0.50f, 0.50f), size * 0.22f, size * 0.28f, 0.0f, 360.0f, 24, color);
            DrawRing(at(0.50f, 0.50f), size * 0.38f, size * 0.44f, 0.0f, 360.0f, 32, color);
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
        case AbilityIcon::CHARGE: // a shield rushing forward
            DrawLineEx(at(0.05f, 0.35f), at(0.35f, 0.35f), size * 0.07f, color);
            DrawLineEx(at(0.05f, 0.65f), at(0.35f, 0.65f), size * 0.07f, color);
            DrawRectangleV(at(0.45f, 0.15f), { size * 0.40f, size * 0.45f }, color);
            DrawTriangle(at(0.45f, 0.60f), at(0.65f, 0.92f), at(0.85f, 0.60f), color);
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
        case AbilityIcon::SHIELD_BASH: // a shield with stars
            DrawRectangleV(at(0.15f, 0.20f), { size * 0.42f, size * 0.42f }, color);
            DrawTriangle(at(0.15f, 0.62f), at(0.36f, 0.92f), at(0.57f, 0.62f), color);
            DrawPoly(at(0.80f, 0.25f), 5, size * 0.11f, 0.0f, enabled ? YELLOW : DARKGRAY);
            DrawPoly(at(0.78f, 0.62f), 5, size * 0.09f, 36.0f, enabled ? YELLOW : DARKGRAY);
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

// The nearest enemy in reach, else a point ahead of the player
static Vector2 AimPoint(const EnemyPool& enemies, Vector2 origin, bool left)
{
    Vector2 aim = { origin.x + (left ? -300.0f : 300.0f), origin.y };
    float best = ATTACK_RANGE;

    for (const Enemy& enemy : enemies.enemies) {
        float distance = Vector2Distance(origin, enemy.position);
        if (!enemy.active || distance >= best) continue;
        best = distance;
        aim = enemy.position;
    }
    return aim;
}

static Vector2 BeamEnd(const Abilities& abilities, const Ability& ability)
{
    Vector2 direction = Vector2Normalize(Vector2Subtract(abilities.target, abilities.origin));
    return Vector2Add(abilities.origin, Vector2Scale(direction, ability.radius));
}

static bool InArea(const Abilities& abilities, const Ability& ability, Vector2 playerCenter, Vector2 position, float radius)
{
    switch (ability.shape) {
        case AbilityShape::BEAM:   return CheckCollisionCircleLine(position, radius + ABILITY_BEAM_WIDTH / 2.0f, abilities.origin, BeamEnd(abilities, ability));
        case AbilityShape::TARGET: return CheckCollisionCircles(abilities.target, ability.radius, position, radius);
        case AbilityShape::AROUND: break;
    }
    return CheckCollisionCircles(playerCenter, ability.radius, position, radius);
}

static void Cast(Abilities& abilities, AbilitySlot& slot, Player& player, const EnemyPool& enemies)
{
    const Ability& ability = ABILITIES[slot.ability];

    player.SpendMana(ability.manaCost);
    slot.cooldown = ability.cooldown * player.getStats().abilityCooldown;

    abilities.casting = slot.ability;
    abilities.castingLevel = slot.level;
    abilities.castTimer = ability.duration;
    abilities.tickTimer = 0.0f;

    // The held arrow wins over the facing, which an attack animation may have turned toward its target
    bool left = player.isFacingLeft();
    if (IsKeyDown(KEY_LEFT) != IsKeyDown(KEY_RIGHT)) left = IsKeyDown(KEY_LEFT);

    abilities.origin = Center(player);
    abilities.target = AimPoint(enemies, abilities.origin, left);
    if (ability.shape != AbilityShape::AROUND) left = abilities.target.x < abilities.origin.x; // aimed spells face their target

    PlaySfx(Sfx::SPELL);
    player.PlayAction(ability.anim, left, ability.duration);
    if (ability.dashSpeed > 0.0f) player.Dash(ability.dashSpeed, ability.duration);
    if (ability.invulnerable) player.MakeInvulnerable(ability.duration);
    if (ability.effect == AbilityEffect::BARRIER) player.RaiseBarrier(RAMPART_BARRIER * player.getStats().maxHealth, RAMPART_TIME);
}

void AbilitiesUpdate(Abilities& abilities, Combat& combat, EnemyPool& enemies, Player& player, float dt)
{
    for (int i = 0; i < ABILITY_SLOTS; i++) {
        AbilitySlot& slot = abilities.slots[i];
        slot.cooldown = std::max(0.0f, slot.cooldown - dt);

        bool ready = slot.ability != NO_ABILITY && slot.cooldown <= 0.0f && abilities.casting == NO_ABILITY;
        if (ready && IsKeyPressed(SLOT_KEYS[i]) && player.getStats().currentMana >= ABILITIES[slot.ability].manaCost) Cast(abilities, slot, player, enemies);
    }

    if (abilities.casting == NO_ABILITY) return;

    const Ability& ability = ABILITIES[abilities.casting];

    if (abilities.tickTimer <= 0.0f) {
        abilities.tickTimer += ability.tickInterval;

        Vector2 playerCenter = Center(player);
        Vector2 center = ability.shape == AbilityShape::TARGET ? abilities.target : playerCenter; // pushed away from it
        float damage = player.getStats().attackDamage * ability.damage * (1.0f + ABILITY_LEVEL_BONUS * (abilities.castingLevel - 1));
        if (player.getCharacter().passive == Passive::ARCANE_MASTERY) damage *= ARCANE_MASTERY_SPELLS;

        for (Enemy& enemy : enemies.enemies) {
            if (!enemy.active || !InArea(abilities, ability, playerCenter, enemy.position, enemy.radius)) continue;

            enemy.knockback = (enemy.position.x < center.x ? -ability.knockback : ability.knockback) * enemy.stagger;
            enemy.slow = std::max(enemy.slow, ability.slow);
            if (ability.effect == AbilityEffect::TAUNT) { // a push that covers most of the gap: about speed / damping pixels
                enemy.knockback = (center.x - enemy.position.x) * TAUNT_PULL * KNOCKBACK_DAMPING * enemy.stagger;
                enemy.weaken = TAUNT_WEAKEN_TIME;
            }
            if (ability.effect == AbilityEffect::STUN) enemy.stun = std::max(enemy.stun, SHIELD_BASH_STUN * enemy.stagger);
            DamageEnemy(combat, player, enemy, damage);
        }
    }

    abilities.tickTimer -= dt;
    abilities.castTimer -= dt;
    if (abilities.castTimer <= 0.0f) abilities.casting = NO_ABILITY;
}

void AbilitiesDraw(const Abilities& abilities, const Player& player)
{
    if (abilities.casting == NO_ABILITY) return;

    const Ability& ability = ABILITIES[abilities.casting];
    float progress = 1.0f - abilities.castTimer / ability.duration;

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
        case AbilityShape::AROUND: {
            Vector2 center = Center(player);
            DrawCircleV(center, ability.radius * progress, Fade(ability.color, 0.25f * (1.0f - progress)));
            DrawRing(center, ability.radius * progress - 6.0f, ability.radius * progress, 0.0f, 360.0f, 48, Fade(ability.color, 1.0f - progress));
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
            DrawText(ability.name, (int)(box.x + (size - MeasureText(ability.name, 10)) / 2.0f), (int)box.y + 51, 10, WHITE);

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

static Rectangle DrawMenuBox(int i, int ability)
{
    Rectangle box = { (GetScreenWidth() - 640.0f) / 2.0f, 280.0f + i * 100.0f, 640.0f, 80.0f };

    DrawRectangleRec(box, Fade(DARKPURPLE, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, WHITE);
    DrawAbilityIcon(ability, { box.x + 44.0f, box.y + 40.0f }, 52.0f, true);
    return box;
}

static void DrawMenuTitle(const char* title)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
    DrawText(title, (GetScreenWidth() - MeasureText(title, 50)) / 2, 190, 50, GOLD);
}

void DrawAbilityMenu(const Run& run, const Abilities& abilities)
{
    DrawMenuTitle("NEW ABILITY");

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        const Ability& ability = ABILITIES[run.choices[i]];
        const AbilitySlot* owned = FindAbility(abilities, run.choices[i]);
        Rectangle box = DrawMenuBox(i, run.choices[i]);

        const char* title = owned ? TextFormat("[%d]  %s  level %d -> %d", i + 1, ability.name, owned->level, owned->level + 1) : TextFormat("[%d]  %s  (new)", i + 1, ability.name);
        DrawText(title, (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(TextFormat("%s - %.0f mana, %.0f s", ability.description, ability.manaCost, ability.cooldown), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
    }
}

void DrawReplaceMenu(const Run& run, const Abilities& abilities)
{
    DrawMenuTitle(TextFormat("Replace with %s?", ABILITIES[run.pendingAbility].name));

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        const Ability& ability = ABILITIES[abilities.slots[i].ability];
        Rectangle box = DrawMenuBox(i, abilities.slots[i].ability);

        DrawText(TextFormat("[%d]  %s  level %d", i + 1, ability.name, abilities.slots[i].level), (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(ability.description, (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
    }

    DrawText("[4]  Go back", (GetScreenWidth() - MeasureText("[4]  Go back", 30)) / 2, 590, 30, WHITE);
}
