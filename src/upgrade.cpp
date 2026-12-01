#include "../include/upgrade.hpp"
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

struct Upgrade {
    const char* label;
    Effect      effects[2]; // the second one is optional (null field)
};

static const float NO_LIMIT = 1000000.0f;

static const Upgrade UPGRADES[] = {
    { "Strength", {
        { "damage", &Stats::attackDamage, 1.0f, UPGRADE_DAMAGE, 0.0f, NO_LIMIT, Display::RATIO },
        {} } },
    { "Haste", {
        { "attack speed", &Stats::attackInterval, UPGRADE_ATTACK_FACTOR, 0.0f, ATTACK_INTERVAL_MIN, NO_LIMIT, Display::INVERSE },
        {} } },
    { "Agility", {
        { "move speed", &Stats::speed, 1.0f, UPGRADE_SPEED, 0.0f, NO_LIMIT, Display::RATIO },
        { "dodge", &Stats::dodge, 1.0f, UPGRADE_DODGE, 0.0f, DODGE_MAX, Display::PERCENT } } },
    { "Vitality", {
        { "max health", &Stats::maxHealth, 1.0f, UPGRADE_MAX_HEALTH, 0.0f, NO_LIMIT, Display::RATIO },
        { "health/s", &Stats::regen, 1.0f, UPGRADE_REGEN, 0.0f, NO_LIMIT, Display::FLAT } } },
    { "Wisdom", {
        { "experience", &Stats::xpGain, 1.0f, UPGRADE_XP_GAIN, 0.0f, NO_LIMIT, Display::RATIO },
        { "pickup range", &Stats::pickupRadius, 1.0f, UPGRADE_PICKUP_RADIUS, 0.0f, NO_LIMIT, Display::RATIO } } },
};
static_assert(std::size(UPGRADES) == UPGRADE_COUNT, "UPGRADE_COUNT must match the table");

// One upgrade can be exhausted (attack interval at its minimum)
static_assert(UPGRADE_COUNT > UPGRADE_CHOICES, "not enough upgrades to choose from");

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

void RollUpgrades(Run& run, const Stats& stats)
{
    int available[UPGRADE_COUNT];
    int count = 0;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (HasEffect(i, stats)) available[count++] = i;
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

static const char* UpgradeText(int upgrade, const Stats& stats, const Stats& base)
{
    const Effect* effects = UPGRADES[upgrade].effects;
    const char* text = EffectText(effects[0], stats, base);

    return effects[1].field ? TextFormat("%s, %s", text, EffectText(effects[1], stats, base)) : text;
}

void DrawTakenUpgrades(const Run& run, const Stats& stats, const Stats& base)
{
    int y = 104;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (run.taken[i] == 0) continue;

        const char* text = TextFormat("%s %d: %s", UPGRADES[i].label, run.taken[i], UpgradeText(i, stats, base));
        DrawRectangle(20, y, MeasureText(text, 20) + 12, 24, Fade(BLACK, 0.6f));
        DrawText(text, 26, y + 2, 20, WHITE);
        y += 28;
    }
}

void DrawUpgradeMenu(const Run& run, const Stats& stats, const Stats& base)
{
    const float width = 640.0f;
    const float height = 80.0f;
    float x = (GetScreenWidth() - width) / 2.0f;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
    DrawText("LEVEL UP", (GetScreenWidth() - MeasureText("LEVEL UP", 60)) / 2, 180, 60, GOLD);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        int choice = run.choices[i];
        Rectangle box = { x, 280.0f + i * (height + 20.0f), width, height };

        DrawRectangleRec(box, Fade(DARKBLUE, 0.8f));
        DrawRectangleLinesEx(box, 2.0f, WHITE);
        DrawText(TextFormat("[%d]  %s %d", i + 1, UPGRADES[choice].label, run.taken[choice] + 1), (int)x + 20, (int)box.y + 10, 30, WHITE);

        // Total once taken
        DrawText(UpgradeText(choice, ApplyUpgrade(choice, stats), base), (int)x + 20, (int)box.y + 48, 20, LIGHTGRAY);
    }
}
