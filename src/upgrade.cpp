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
    { "Attack interval", &Stats::attackInterval, UPGRADE_ATTACK_FACTOR, 0.0f,                  ATTACK_INTERVAL_MIN },
    { "Move speed",      &Stats::speed,          1.0f,                  UPGRADE_SPEED,         0.0f },
    { "Max health",      &Stats::maxHealth,      1.0f,                  UPGRADE_MAX_HEALTH,    0.0f },
    { "Pickup radius",   &Stats::pickupRadius,   1.0f,                  UPGRADE_PICKUP_RADIUS, 0.0f },
};
static const int UPGRADE_COUNT = (int)std::size(UPGRADES);

// One upgrade can be exhausted (attack interval at its minimum)
static_assert(std::size(UPGRADES) > UPGRADE_CHOICES, "not enough upgrades to choose from");

static float UpgradedValue(const Upgrade& upgrade, const Stats& stats)
{
    return std::max(upgrade.minimum, stats.*upgrade.field * upgrade.factor + upgrade.add);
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
        DrawText(TextFormat("[%d]  %s  %.2f -> %.2f", i + 1, upgrade.label, stats.*upgrade.field, UpgradedValue(upgrade, stats)),
            (int)x + 20, (int)box.y + 20, 30, WHITE);
    }
}
