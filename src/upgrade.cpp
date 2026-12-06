#include "../include/upgrade.hpp"
#include "../include/ui.hpp"
#include "../include/config.hpp"
#include <algorithm>
#include <cmath>
#include <iterator>

// How the value of a stat is shown to the player
enum class Display {
    RATIO,   // bonus compared to the base value
    INVERSE, // same, for a stat that improves when it decreases
    PERCENT, // the value itself, in percent
    FLAT     // the value itself
};

// New value = clamp(value * factor + add, minimum, maximum)
struct Effect {
    const char*  label;
    float Stats::*field;
    float        factor;
    float        add;
    float        minimum;
    float        maximum;
    Display      display;
};

enum class Icon {
    SWORD,
    BOLT,
    ARROWS,
    HEART,
    STAR,
    ORB,
    CROSSHAIR,
    SHIELD
};

struct Upgrade {
    const char* label;
    Icon        icon;
    Effect      effects[2]; // the second one is optional (null field)
    bool        needsAbility = false;
};

static const float NO_LIMIT = 1000000.0f;

static const Upgrade UPGRADES[] = {
    { "Strength", Icon::SWORD, {
        { "damage", &Stats::attackDamage, 1.0f, UPGRADE_DAMAGE, 0.0f, NO_LIMIT, Display::RATIO },
        {} } },
    { "Attack Haste", Icon::BOLT, {
        { "attack speed", &Stats::attackInterval, UPGRADE_ATTACK_FACTOR, 0.0f, ATTACK_INTERVAL_MIN, NO_LIMIT, Display::INVERSE },
        {} } },
    { "Agility", Icon::ARROWS, {
        { "move speed", &Stats::speed, 1.0f, UPGRADE_SPEED, 0.0f, NO_LIMIT, Display::RATIO },
        { "dodge", &Stats::dodge, 1.0f, UPGRADE_DODGE, 0.0f, DODGE_MAX, Display::PERCENT } } },
    { "Vitality", Icon::HEART, {
        { "max health", &Stats::maxHealth, 1.0f, UPGRADE_MAX_HEALTH, 0.0f, NO_LIMIT, Display::RATIO },
        { "health/s", &Stats::regen, 1.0f, UPGRADE_REGEN, 0.0f, NO_LIMIT, Display::FLAT } } },
    { "Wisdom", Icon::STAR, {
        { "experience", &Stats::xpGain, 1.0f, UPGRADE_XP_GAIN, 0.0f, NO_LIMIT, Display::RATIO },
        { "pickup range", &Stats::pickupRadius, 1.0f, UPGRADE_PICKUP_RADIUS, 0.0f, NO_LIMIT, Display::RATIO } } },
    { "Ability Haste", Icon::ORB, {
        { "ability speed", &Stats::abilityCooldown, UPGRADE_COOLDOWN, 0.0f, COOLDOWN_MIN, NO_LIMIT, Display::INVERSE },
        { "mana regen", &Stats::manaRegen, 1.0f, UPGRADE_MANA_REGEN, 0.0f, NO_LIMIT, Display::RATIO } }, true },
    { "Precision", Icon::CROSSHAIR, {
        { "crit chance", &Stats::critChance, 1.0f, UPGRADE_CRIT_CHANCE, 0.0f, CRIT_CHANCE_MAX, Display::PERCENT },
        { "crit damage", &Stats::critDamage, 1.0f, UPGRADE_CRIT_DAMAGE, 0.0f, NO_LIMIT, Display::PERCENT } } },
    { "Armor", Icon::SHIELD, {
        { "armor", &Stats::armor, 1.0f, UPGRADE_ARMOR, 0.0f, ARMOR_MAX, Display::PERCENT },
        {} } },
};
static_assert(std::size(UPGRADES) == UPGRADE_COUNT, "UPGRADE_COUNT must match the table");

// Four upgrades can be unavailable: both hastes, Precision and Armor at their limit, or no ability yet
static_assert(UPGRADE_COUNT - 4 >= UPGRADE_CHOICES, "not enough upgrades to choose from");

Stats ApplyUpgrade(int upgrade, Stats stats)
{
    float oldMaxHealth = stats.maxHealth;

    for (const Effect& effect : UPGRADES[upgrade].effects) {
        if (!effect.field) continue;
        stats.*effect.field = std::clamp(stats.*effect.field * effect.factor + effect.add, effect.minimum, effect.maximum);
    }

    // Raising the max health also heals by the same amount
    stats.currentHealth += stats.maxHealth - oldMaxHealth;
    return stats;
}

// The main effect decides whether an upgrade is exhausted
static bool HasEffect(int upgrade, const Stats& stats)
{
    float Stats::*field = UPGRADES[upgrade].effects[0].field;
    return ApplyUpgrade(upgrade, stats).*field != stats.*field;
}

void RollUpgrades(Run& run, const Stats& stats, bool hasAbility)
{
    int available[UPGRADE_COUNT];
    int count = 0;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (HasEffect(i, stats) && (hasAbility || !UPGRADES[i].needsAbility)) available[count++] = i;
    }

    // Partial shuffle, so the choices are distinct
    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        std::swap(available[i], available[GetRandomValue(i, count - 1)]);
        run.choices[i] = available[i];
    }
}

// Example: "+40% damage". The text is only valid until a few other TextFormat calls.
static const char* EffectText(const Effect& effect, const Stats& stats, const Stats& base)
{
    float value = stats.*effect.field;
    float baseValue = base.*effect.field;

    switch (effect.display) {
        case Display::RATIO:   return TextFormat("+%.0f%% %s", (value / baseValue - 1.0f) * 100.0f, effect.label);
        case Display::INVERSE: return TextFormat("+%.0f%% %s", (baseValue / value - 1.0f) * 100.0f, effect.label);
        case Display::PERCENT: return TextFormat("%.0f%% %s", value * 100.0f, effect.label);
        default:               return TextFormat("+%.1f %s", value, effect.label);
    }
}

static const char* UpgradeText(int upgrade, const Stats& stats, const Stats& base, bool canRegen)
{
    const Effect* effects = UPGRADES[upgrade].effects;
    const char* text = EffectText(effects[0], stats, base);
    bool second = effects[1].field && (canRegen || effects[1].field != &Stats::regen);

    return second ? TextFormat("%s, %s", text, EffectText(effects[1], stats, base)) : text;
}

// Icons are drawn in a 0..1 square. Triangles are listed counterclockwise, as Raylib requires.
static void DrawIcon(Icon icon, float x, float y, float size)
{
    auto at = [&](float px, float py) { return Vector2{ x + px * size, y + py * size }; };

    switch (icon) {
        case Icon::SWORD:
            DrawLineEx(at(0.85f, 0.12f), at(0.32f, 0.65f), size * 0.12f, LIGHTGRAY);
            DrawLineEx(at(0.18f, 0.52f), at(0.46f, 0.80f), size * 0.10f, GOLD);
            DrawLineEx(at(0.30f, 0.68f), at(0.14f, 0.86f), size * 0.12f, BROWN);
            break;
        case Icon::BOLT:
            DrawTriangle(at(0.62f, 0.06f), at(0.20f, 0.58f), at(0.52f, 0.58f), YELLOW);
            DrawTriangle(at(0.48f, 0.42f), at(0.38f, 0.94f), at(0.80f, 0.42f), YELLOW);
            break;
        case Icon::ARROWS:
            DrawTriangle(at(0.14f, 0.18f), at(0.14f, 0.82f), at(0.52f, 0.50f), LIME);
            DrawTriangle(at(0.50f, 0.18f), at(0.50f, 0.82f), at(0.88f, 0.50f), LIME);
            break;
        case Icon::HEART:
            DrawCircleV(at(0.32f, 0.35f), size * 0.21f, RED);
            DrawCircleV(at(0.68f, 0.35f), size * 0.21f, RED);
            DrawTriangle(at(0.13f, 0.43f), at(0.50f, 0.90f), at(0.87f, 0.43f), RED);
            break;
        case Icon::STAR:
            DrawTriangle(at(0.50f, 0.06f), at(0.14f, 0.70f), at(0.86f, 0.70f), SKYBLUE);
            DrawTriangle(at(0.14f, 0.28f), at(0.50f, 0.92f), at(0.86f, 0.28f), SKYBLUE);
            break;
        case Icon::ORB:
            DrawCircleV(at(0.50f, 0.50f), size * 0.40f, VIOLET);
            DrawCircleV(at(0.38f, 0.36f), size * 0.12f, WHITE);
            break;
        case Icon::CROSSHAIR:
            DrawRing(at(0.50f, 0.50f), size * 0.26f, size * 0.36f, 0.0f, 360.0f, 24, ORANGE);
            DrawLineEx(at(0.50f, 0.02f), at(0.50f, 0.30f), size * 0.08f, ORANGE);
            DrawLineEx(at(0.50f, 0.70f), at(0.50f, 0.98f), size * 0.08f, ORANGE);
            DrawLineEx(at(0.02f, 0.50f), at(0.30f, 0.50f), size * 0.08f, ORANGE);
            DrawLineEx(at(0.70f, 0.50f), at(0.98f, 0.50f), size * 0.08f, ORANGE);
            break;
        case Icon::SHIELD:
            DrawRectangleV(at(0.18f, 0.10f), { size * 0.64f, size * 0.44f }, { 120, 140, 170, 255 });
            DrawTriangle(at(0.18f, 0.53f), at(0.50f, 0.94f), at(0.82f, 0.53f), { 120, 140, 170, 255 });
            DrawLineEx(at(0.50f, 0.16f), at(0.50f, 0.84f), size * 0.08f, LIGHTGRAY);
            break;
    }
}

void DrawTakenUpgrades(const Run& run)
{
    const float size = 40.0f;
    float x = 20.0f;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (run.taken[i] == 0) continue;

        DrawRectangleRec({ x, 102.0f, size, size }, Fade(BLACK, 0.6f));
        DrawIcon(UPGRADES[i].icon, x + 4.0f, 104.0f, size - 12.0f);

        const char* level = TextFormat("%d", run.taken[i]);
        DrawText(level, (int)(x + size) - MeasureText(level, 20) - 2, 124, 20, WHITE);
        x += size + 6.0f;
    }
}

void DrawUpgradeMenu(const Run& run, const Stats& stats, const Stats& base, bool canRegen, float time)
{
    const float width = 640.0f;
    const float height = 80.0f;
    const float x = (GetScreenWidth() - width) / 2.0f;

    DrawMenuTitle("LEVEL UP", 180.0f, 60.0f, GOLD, time, true);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        int choice = run.choices[i];
        Rectangle box = { x, 280.0f + i * (height + 20.0f), width, height };
        if (!CardIntro(box, i, time)) continue;

        DrawRectangleRec(box, Fade(DARKBLUE, 0.8f));
        DrawRectangleLinesEx(box, 2.0f, WHITE);
        DrawIcon(UPGRADES[choice].icon, box.x + 14.0f, box.y + 12.0f, height - 24.0f);
        DrawText(TextFormat("[%d]  %s %d", i + 1, UPGRADES[choice].label, run.taken[choice] + 1), (int)box.x + 90, (int)box.y + 10, 30, WHITE);

        // Total once taken
        DrawText(UpgradeText(choice, ApplyUpgrade(choice, stats), base, canRegen), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }
}

const char* UpgradeLabel(int upgrade)
{
    return UPGRADES[upgrade].label;
}
