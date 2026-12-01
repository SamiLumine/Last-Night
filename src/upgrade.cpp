#include "../include/upgrade.hpp"
#include "../include/config.hpp"
#include <algorithm>
#include <iterator>

struct Upgrade {
    const char*  label;
    float Stats::*field;
    float        factor;
    float        add;
    float        minimum;
};

// New value = max(minimum, value * factor + add)
static const Upgrade UPGRADES[] = {
    { "Damage",          &Stats::attackDamage,   1.0f,                  UPGRADE_DAMAGE,        0.0f },
    { "Attack speed",    &Stats::attackInterval, UPGRADE_ATTACK_FACTOR, 0.0f,                  ATTACK_INTERVAL_MIN },
    { "Move speed",      &Stats::speed,          1.0f,                  UPGRADE_SPEED,         0.0f },
    { "Max health",      &Stats::maxHealth,      1.0f,                  UPGRADE_MAX_HEALTH,    0.0f },
    { "Pickup radius",   &Stats::pickupRadius,   1.0f,                  UPGRADE_PICKUP_RADIUS, 0.0f },
};
static_assert(std::size(UPGRADES) == UPGRADE_COUNT, "UPGRADE_COUNT must match the table");

// One upgrade can be exhausted (attack interval at its minimum)
static_assert(UPGRADE_COUNT > UPGRADE_CHOICES, "not enough upgrades to choose from");

static float UpgradedValue(const Upgrade& upgrade, const Stats& stats)
{
    return std::max(upgrade.minimum, stats.*upgrade.field * upgrade.factor + upgrade.add);
}

// The attack interval is shown as an attack speed (shots per second), so that it grows
static float DisplayedValue(const Upgrade& upgrade, float value)
{
    return upgrade.field == &Stats::attackInterval ? 1.0f / value : value;
}

void RollUpgrades(Run& run, const Stats& stats)
{
    int available[UPGRADE_COUNT];
    int count = 0;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (UpgradedValue(UPGRADES[i], stats) != stats.*UPGRADES[i].field) available[count++] = i;
    }

    // Partial shuffle, so the choices are distinct
    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        std::swap(available[i], available[GetRandomValue(i, count - 1)]);
        run.choices[i] = available[i];
    }
}

Stats ApplyUpgrade(int upgrade, Stats stats)
{
    float oldMaxHealth = stats.maxHealth;

    stats.*UPGRADES[upgrade].field = UpgradedValue(UPGRADES[upgrade], stats);

    // Raising the max health also heals by the same amount
    stats.currentHealth += stats.maxHealth - oldMaxHealth;
    return stats;
}

void DrawTakenUpgrades(const Run& run, const Stats& stats)
{
    int y = 104;

    for (int i = 0; i < UPGRADE_COUNT; i++) {
        if (run.taken[i] == 0) continue;

        const char* text = TextFormat("%s x%d  (%.4g)", UPGRADES[i].label, run.taken[i], DisplayedValue(UPGRADES[i], stats.*UPGRADES[i].field));
        DrawRectangle(20, y, MeasureText(text, 20) + 12, 24, Fade(BLACK, 0.6f));
        DrawText(text, 26, y + 2, 20, WHITE);
        y += 28;
    }
}

void DrawUpgradeMenu(const Run& run, const Stats& stats)
{
    const float width = 640.0f;
    const float height = 70.0f;
    float x = (GetScreenWidth() - width) / 2.0f;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
    DrawText("LEVEL UP", (GetScreenWidth() - MeasureText("LEVEL UP", 60)) / 2, 180, 60, GOLD);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        const Upgrade& upgrade = UPGRADES[run.choices[i]];
        Rectangle box = { x, 280.0f + i * (height + 20.0f), width, height };

        DrawRectangleRec(box, Fade(DARKBLUE, 0.8f));
        DrawRectangleLinesEx(box, 2.0f, WHITE);
        DrawText(TextFormat("[%d]  %s  %.2f -> %.2f", i + 1, upgrade.label,
            DisplayedValue(upgrade, stats.*upgrade.field), DisplayedValue(upgrade, UpgradedValue(upgrade, stats))),
            (int)x + 20, (int)box.y + 20, 30, WHITE);
    }
}
