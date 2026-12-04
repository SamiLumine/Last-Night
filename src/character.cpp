#include "../include/character.hpp"
#include "../include/run.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Row and frame count of each animation, in the order of PlayerAnimState:
// idle, walk, run, jump start, jump air, fall, wall slide, wall jump, grab, climb,
// attack 1 (basic attack), attack 2, attack 3, dash, landing, hit, death
static const SpriteSheet SWORDSMAN_SHEET = {
    "assets/sprite-sheets/main-character.png", 128.0f, 128.0f, 3.0f, { 48.0f, 48.0f, 32.0f, 32.0f },
    { {1, 10}, {3, 10}, {6, 10}, {10, 6}, {11, 4}, {12, 3}, {13, 4}, {14, 4}, {15, 7}, {16, 11},
      {17, 3}, {19, 6}, {21, 12}, {5, 5}, {8, 7}, {23, 6}, {24, 23} }
};

// Rows: idle, run, attack 1 (big orb), attack 2 (bolt), jump, fall, hit, death. Walking uses the run.
static const SpriteSheet WIZARD_SHEET = {
    "assets/sprite-sheets/wizard.png", 231.0f, 190.0f, 1.3f, { 73.0f, 66.0f, 74.0f, 74.0f },
    { {0, 6}, {1, 8}, {1, 8}, {4, 2}, {4, 2}, {5, 2}, {5, 2}, {4, 2}, {0, 6}, {0, 6},
      {3, 8}, {2, 8}, {3, 8}, {1, 8}, {2, 8}, {6, 4}, {7, 7} }
};

// Rows: idle, run, jump, fall, attack (shot), hit, death. Walking uses the run, every action the shot.
static const SpriteSheet ARCHER_SHEET = {
    "assets/sprite-sheets/archer.png", 100.0f, 100.0f, 3.0f, { 36.0f, 34.0f, 28.0f, 32.0f },
    { {0, 10}, {1, 8}, {1, 8}, {2, 2}, {2, 2}, {3, 2}, {3, 2}, {2, 2}, {0, 10}, {0, 10},
      {4, 6}, {4, 6}, {4, 6}, {1, 8}, {4, 6}, {5, 3}, {6, 10} }
};

// maxHealth, currentHealth, speed, dodge, attackDamage, attackInterval, pickupRadius, regen, xpGain,
// maxMana, currentMana, manaRegen, abilityCooldown, critChance, critDamage, armor, invulnTime
const Character CHARACTERS[CHARACTER_COUNT] = {
    { Hero::SWORDSMAN, "Swordsman", "Melee", AttackClass::MELEE, Passive::LIFE_STEAL, "Life Steal", &SWORDSMAN_SHEET,
      { SWORDSMAN_MAX_HEALTH, SWORDSMAN_MAX_HEALTH, SWORDSMAN_SPEED, SWORDSMAN_DODGE, SWORDSMAN_DAMAGE, SWORDSMAN_ATTACK_INTERVAL, PICKUP_RADIUS, SWORDSMAN_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, SWORDSMAN_CRIT_CHANCE, CRIT_DAMAGE, SWORDSMAN_ARMOR, SWORDSMAN_INVULN_TIME },
      { SWORDSMAN_GROWTH_HEALTH, SWORDSMAN_GROWTH_ARMOR, SWORDSMAN_GROWTH_DAMAGE, SWORDSMAN_GROWTH_CRIT }, false },
    { Hero::WIZARD, "Wizard", "Caster", AttackClass::RANGED, Passive::ARCANE_MASTERY, "Arcane Mastery", &WIZARD_SHEET,
      { WIZARD_MAX_HEALTH, WIZARD_MAX_HEALTH, WIZARD_SPEED, WIZARD_DODGE, WIZARD_DAMAGE, WIZARD_ATTACK_INTERVAL, PICKUP_RADIUS, WIZARD_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, WIZARD_CRIT_CHANCE, CRIT_DAMAGE, WIZARD_ARMOR, WIZARD_INVULN_TIME },
      { WIZARD_GROWTH_HEALTH, WIZARD_GROWTH_ARMOR, WIZARD_GROWTH_DAMAGE, WIZARD_GROWTH_CRIT }, true },
    { Hero::ARCHER, "Archer", "Ranged", AttackClass::RANGED, Passive::EXPLOSIVE_ARROWS, "Explosive Arrows", &ARCHER_SHEET,
      { ARCHER_MAX_HEALTH, ARCHER_MAX_HEALTH, ARCHER_SPEED, ARCHER_DODGE, ARCHER_DAMAGE, ARCHER_ATTACK_INTERVAL, PICKUP_RADIUS, ARCHER_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, ARCHER_CRIT_CHANCE, ARCHER_CRIT_DAMAGE, ARCHER_ARMOR, ARCHER_INVULN_TIME },
      { ARCHER_GROWTH_HEALTH, ARCHER_GROWTH_ARMOR, ARCHER_GROWTH_DAMAGE, ARCHER_GROWTH_CRIT }, true },
};

const char* PassiveDescription(const Character& character)
{
    switch (character.passive) {
        case Passive::LIFE_STEAL:
            return TextFormat("Hits and spells heal %.2f%% of their damage.%s", LIFE_STEAL * 100.0f, character.canRegen ? "" : " No natural regen.");
        case Passive::EXPLOSIVE_ARROWS:
            return TextFormat("Critical arrows explode: %.0f%% damage to enemies nearby.", EXPLOSIVE_ARROW_DAMAGE * 100.0f);
        case Passive::ARCANE_MASTERY:
            return TextFormat("Spells deal x%.0f damage. Each bolt that hits gives %.1f mana.", ARCANE_MASTERY_SPELLS, ARCANE_MASTERY_MANA);
    }
    return "";
}

static void DrawPassiveIcon(Passive passive, Vector2 center, float size)
{
    switch (passive) {
        case Passive::LIFE_STEAL: // blood drop
            DrawCircleV({ center.x, center.y + size * 0.1f }, size * 0.23f, RED);
            DrawTriangle({ center.x, center.y - size * 0.34f }, { center.x - size * 0.22f, center.y + size * 0.04f }, { center.x + size * 0.22f, center.y + size * 0.04f }, RED);
            break;
        case Passive::ARCANE_MASTERY: // star burst
            DrawPoly(center, 4, size * 0.42f, 0.0f, VIOLET);
            DrawPoly(center, 4, size * 0.42f, 45.0f, VIOLET);
            DrawCircleV(center, size * 0.16f, WHITE);
            break;
        case Passive::EXPLOSIVE_ARROWS: // arrow into a blast
            DrawCircleV({ center.x + size * 0.18f, center.y - size * 0.18f }, size * 0.22f, ORANGE);
            DrawCircleV({ center.x + size * 0.18f, center.y - size * 0.18f }, size * 0.11f, YELLOW);
            DrawLineEx({ center.x - size * 0.36f, center.y + size * 0.36f }, { center.x + size * 0.1f, center.y - size * 0.1f }, size * 0.07f, BEIGE);
            DrawTriangle({ center.x + size * 0.16f, center.y - size * 0.16f }, { center.x - size * 0.06f, center.y - size * 0.1f }, { center.x + size * 0.1f, center.y + size * 0.06f }, LIGHTGRAY);
            break;
    }
}

void DrawPassive(const Character& character)
{
    const Rectangle badge = { 330.0f, 20.0f, 48.0f, 48.0f };

    DrawRectangleRec(badge, Fade(BLACK, 0.6f));
    DrawRectangleLinesEx(badge, 2.0f, GOLD);
    DrawPassiveIcon(character.passive, { badge.x + 24.0f, badge.y + 24.0f }, 44.0f);

    if (!CheckCollisionPointRec(GetMousePosition(), badge)) return;

    const char* title = TextFormat("%s - %s", character.name, character.passiveName);
    const char* text = PassiveDescription(character);
    const float width = (float)std::max(MeasureText(title, 20), MeasureText(text, 20)) + 20.0f;
    const Rectangle box = { badge.x, badge.y + badge.height + 6.0f, width, 58.0f };

    DrawRectangleRec(box, Fade(BLACK, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, GOLD);
    DrawText(title, (int)box.x + 10, (int)box.y + 6, 20, GOLD);
    DrawText(text, (int)box.x + 10, (int)box.y + 32, 20, WHITE);
}

void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT], const float best[CHARACTER_COUNT])
{
    const float width = 400.0f;
    const float height = 456.0f;
    const float gap = 20.0f;
    const float x0 = (GetScreenWidth() - CHARACTER_COUNT * width - (CHARACTER_COUNT - 1) * gap) / 2.0f;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
    DrawText("CHOOSE YOUR HERO", (GetScreenWidth() - MeasureText("CHOOSE YOUR HERO", 50)) / 2, 60, 50, GOLD);

    for (int i = 0; i < CHARACTER_COUNT; i++) {
        const Character& character = CHARACTERS[i];
        const SpriteSheet& sheet = *character.sprite;
        Rectangle card = { x0 + i * (width + gap), 150.0f, width, height };

        DrawRectangleRec(card, Fade(DARKBLUE, 0.85f));
        DrawRectangleLinesEx(card, 2.0f, WHITE);
        DrawText(TextFormat("[%d]  %s", i + 1, character.name), (int)card.x + 20, (int)card.y + 16, 30, WHITE);
        DrawText(character.className, (int)card.x + 20, (int)card.y + 52, 20, LIGHTGRAY);
        if (best[i] > 0.0f) {
            char time[16];
            FormatTime(time, sizeof time, best[i]);
            const char* label = TextFormat("Best %s", time);
            DrawText(label, (int)(card.x + width) - 20 - MeasureText(label, 20), (int)card.y + 52, 20, GOLD);
        }

        // Idle animation, scaled so that both characters look the same height
        const Animation& idle = sheet.animations[(int)PlayerAnimState::IDLE];
        int frame = (int)(GetTime() * 8.0) % idle.frameCount;
        Rectangle src = { frame * sheet.frameWidth, idle.row * sheet.frameHeight, sheet.frameWidth, sheet.frameHeight };
        float scale = sheet.scale * 1.2f;
        Rectangle dest = { card.x + (width - sheet.frameWidth * scale) / 2.0f, card.y + 220.0f - (sheet.hitbox.y + sheet.hitbox.height) * scale, sheet.frameWidth * scale, sheet.frameHeight * scale };
        DrawTexturePro(textures[i], src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);

        DrawPassiveIcon(character.passive, { card.x + 40.0f, card.y + 290.0f }, 44.0f);
        DrawText(character.passiveName, (int)card.x + 74, (int)card.y + 280, 24, GOLD);

        // The description wraps on two lines at the first space after the middle
        const char* text = PassiveDescription(character);
        int length = (int)TextLength(text);
        int split = length;
        for (int k = length / 2; k < length; k++) {
            if (text[k] == ' ') { split = k; break; }
        }

        DrawRectangle((int)card.x + 16, (int)card.y + 318, (int)width - 32, 1, Fade(WHITE, 0.4f));
        DrawText(TextFormat("%.*s", split, text), (int)card.x + 20, (int)card.y + 330, 20, WHITE);
        if (split < length) DrawText(text + split + 1, (int)card.x + 20, (int)card.y + 356, 20, WHITE);

        const Stats& base = character.base;
        DrawText(TextFormat("Health %.0f   Damage %.0f   Speed %.0f", base.maxHealth, base.attackDamage, base.speed), (int)card.x + 20, (int)card.y + 386, 18, LIGHTGRAY);
        DrawText(TextFormat("Armor %.0f%%   Dodge %.0f%%   Crit %.0f%%", base.armor * 100.0f, base.dodge * 100.0f, base.critChance * 100.0f), (int)card.x + 20, (int)card.y + 406, 18, LIGHTGRAY);

        // Growth per level: only the stats that grow
        const Growth& growth = character.growth;
        char perLevel[128] = "Per level:";
        auto add = [&](float value, const char* format) {
            if (value > 0.0f) snprintf(perLevel + strlen(perLevel), sizeof(perLevel) - strlen(perLevel), format, value);
        };
        add(growth.maxHealth, "  +%.0f health");
        add(growth.armor * 100.0f, "  +%.1f%% armor");
        add(growth.attackDamage, "  +%.0f damage");
        add(growth.critChance * 100.0f, "  +%.1f%% crit");
        DrawText(perLevel, (int)card.x + 20, (int)card.y + 430, 16, GOLD);
    }

    DrawText("Press 1, 2 or 3", (GetScreenWidth() - MeasureText("Press 1, 2 or 3", 24)) / 2, 620, 24, LIGHTGRAY);
}

void DrawStatsPanel(const Character& character, const Stats& stats)
{
    const int count = 15;
    const float width = 230.0f;
    const float x = GetScreenWidth() - width - 20.0f;
    const float y = 100.0f;
    const Rectangle panel = { x, y, width, 36.0f + count * 22.0f };

    DrawRectangleRec(panel, Fade(BLACK, 0.75f));
    DrawRectangleLinesEx(panel, 2.0f, GOLD);
    DrawText("STATS", (int)x + 12, (int)y + 8, 20, GOLD);

    // TextFormat reuses only a few buffers: each line is drawn as soon as it is formatted
    int row = 0;
    auto line = [&](const char* label, const char* value) {
        DrawText(label, (int)x + 12, (int)y + 34 + row * 22, 18, LIGHTGRAY);
        DrawText(value, (int)(x + width) - 12 - MeasureText(value, 18), (int)y + 34 + row * 22, 18, WHITE);
        row++;
    };

    line("Damage", TextFormat("%.0f", stats.attackDamage));
    line("Attacks/s", TextFormat("%.2f", 1.0f / stats.attackInterval));
    line("Crit chance", TextFormat("%.0f%%", stats.critChance * 100.0f));
    line("Crit damage", TextFormat("%.0f%%", stats.critDamage * 100.0f));
    line("Move speed", TextFormat("%.0f", stats.speed));
    line("Dodge", TextFormat("%.0f%%", stats.dodge * 100.0f));
    line("Armor", TextFormat("%.0f%%", stats.armor * 100.0f));
    line("Invulnerability", TextFormat("%.2f s", stats.invulnTime));
    line("Max health", TextFormat("%.0f", stats.maxHealth));
    line("Health/s", character.canRegen ? TextFormat("%.1f", stats.regen) : "none");
    line("Experience", TextFormat("%.0f%%", stats.xpGain * 100.0f));
    line("Pickup range", TextFormat("%.0f", stats.pickupRadius));
    line("Mana/s", TextFormat("%.1f", stats.manaRegen));
    line("Ability speed", TextFormat("%.0f%%", 100.0f / stats.abilityCooldown));

    switch (character.passive) {
        case Passive::LIFE_STEAL:   line("Life steal", TextFormat("%.2f%%", LIFE_STEAL * 100.0f)); break;
        case Passive::EXPLOSIVE_ARROWS: line("Blast damage", TextFormat("%.0f", stats.attackDamage * EXPLOSIVE_ARROW_DAMAGE)); break;
        case Passive::ARCANE_MASTERY:   line("Spell damage", TextFormat("x%.0f", ARCANE_MASTERY_SPELLS)); break;
    }
}
