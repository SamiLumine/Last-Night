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

struct Upgrade {
    const char* label;
    const char* icon;       // in assets/icons/
    Effect      effects[2]; // the second one is optional (null field)
    bool        needsAbility = false;
};

static const float NO_LIMIT = 1000000.0f;

static const Upgrade UPGRADES[] = {
    { "Strength", "strength", {
        { "damage", &Stats::attackDamage, 1.0f, UPGRADE_DAMAGE, 0.0f, NO_LIMIT, Display::RATIO },
        {} } },
    { "Attack Haste", "attack-haste", {
        { "attack speed", &Stats::attackInterval, UPGRADE_ATTACK_FACTOR, 0.0f, ATTACK_INTERVAL_MIN, NO_LIMIT, Display::INVERSE },
        {} } },
    { "Agility", "agility", {
        { "move speed", &Stats::speed, 1.0f, UPGRADE_SPEED, 0.0f, NO_LIMIT, Display::RATIO },
        { "dodge", &Stats::dodge, 1.0f, UPGRADE_DODGE, 0.0f, NO_LIMIT, Display::PERCENT } } },
    { "Vitality", "vitality", {
        { "max health", &Stats::maxHealth, 1.0f, UPGRADE_MAX_HEALTH, 0.0f, NO_LIMIT, Display::RATIO },
        { "health/s", &Stats::regen, 1.0f, UPGRADE_REGEN, 0.0f, NO_LIMIT, Display::FLAT } } },
    { "Wisdom", "wisdom", {
        { "experience", &Stats::xpGain, 1.0f, UPGRADE_XP_GAIN, 0.0f, NO_LIMIT, Display::RATIO },
        { "pickup range", &Stats::pickupRadius, 1.0f, UPGRADE_PICKUP_RADIUS, 0.0f, NO_LIMIT, Display::RATIO } } },
    { "Ability Haste", "ability-haste", {
        { "ability speed", &Stats::abilityCooldown, UPGRADE_COOLDOWN, 0.0f, COOLDOWN_MIN, NO_LIMIT, Display::INVERSE },
        { "mana regen", &Stats::manaRegen, 1.0f, UPGRADE_MANA_REGEN, 0.0f, NO_LIMIT, Display::RATIO } }, true },
    { "Precision", "precision", {
        { "crit chance", &Stats::critChance, 1.0f, UPGRADE_CRIT_CHANCE, 0.0f, NO_LIMIT, Display::PERCENT },
        { "crit damage", &Stats::critDamage, 1.0f, UPGRADE_CRIT_DAMAGE, 0.0f, NO_LIMIT, Display::PERCENT } } },
    { "Armor", "armor", {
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
    // The caps of the hero
    stats.dodge = std::min(stats.dodge, stats.dodgeMax);
    stats.critChance = std::min(stats.critChance, stats.critChanceMax);
    stats.critDamage = std::min(stats.critDamage, stats.critDamageMax);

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
    bool second = effects[1].field && (canRegen || effects[1].field != &Stats::regen) && (stats.dodgeMax > 0.0f || effects[1].field != &Stats::dodge);

    return second ? TextFormat("%s, %s", text, EffectText(effects[1], stats, base)) : text;
}

static Texture2D upgradeIcons[UPGRADE_COUNT] = {}; // empty until UpgradeIconsLoad, as in the simulator

void UpgradeIconsLoad()
{
    for (int i = 0; i < UPGRADE_COUNT; i++) upgradeIcons[i] = LoadIcon(UPGRADES[i].icon);
}

void UpgradeIconsUnload()
{
    for (Texture2D& icon : upgradeIcons) UnloadTexture(icon);
}

bool DrawTakenUpgrades(const Run& run, Vector2 corner)
{
    const float size = 48.0f; // the icon at twice its size
    float x = corner.x;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (run.taken[i] == 0) continue;

        DrawPixelIcon(upgradeIcons[i], { x + size / 2.0f, corner.y + size / 2.0f }, 2, WHITE);
        DrawIconCount(run.taken[i], { x + size, corner.y + size });
        x += size + 6.0f;
    }
    return x > corner.x;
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
        DrawPixelIcon(upgradeIcons[choice], { box.x + 44.0f, box.y + height / 2.0f }, 3, WHITE);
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
