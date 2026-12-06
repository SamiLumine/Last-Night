#include "../include/character.hpp"
#include "../include/run.hpp"
#include "../include/ui.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>

// Row and frame count of each animation, in the order of PlayerAnimState:
// idle, walk, run, jump start, jump air, fall, wall slide, wall jump, grab, climb,
// attack 1 (basic attack), attack 2, attack 3, dash, landing, hit, death

// Martial Hero by LuizMelo, CC0. Rows: idle, run, jump, fall, attack 1, attack 2, hit, death.
// Walking uses the run; the abilities use both attacks.
static const SpriteSheet SWORDSMAN_SHEET = {
    "assets/sprite-sheets/swordsman.png", 200.0f, 200.0f, 2.2f, { 76.0f, 70.0f, 36.0f, 52.0f },
    { {0, 8}, {1, 8}, {1, 8}, {2, 2}, {2, 2}, {3, 2}, {3, 2}, {2, 2}, {0, 8}, {0, 8},
      {4, 6}, {5, 6}, {4, 6}, {1, 8}, {5, 6}, {6, 4}, {7, 6} }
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

// Hero Knight by LuizMelo, CC0. Rows: idle, run, jump, fall, attack 1, attack 2, hit, death.
// Walking uses the run; the abilities use both attacks.
static const SpriteSheet KNIGHT_SHEET = {
    "assets/sprite-sheets/knight.png", 180.0f, 180.0f, 2.2f, { 74.0f, 60.0f, 36.0f, 54.0f },
    { {0, 11}, {1, 8}, {1, 8}, {2, 3}, {2, 3}, {3, 3}, {3, 3}, {2, 3}, {0, 11}, {0, 11},
      {4, 7}, {5, 7}, {4, 7}, {1, 8}, {5, 7}, {6, 4}, {7, 11} }
};

// maxHealth, currentHealth, speed, dodge, attackDamage, attackInterval, pickupRadius, regen, xpGain,
// maxMana, currentMana, manaRegen, abilityCooldown, critChance, critDamage, armor, invulnTime
const Character CHARACTERS[CHARACTER_COUNT] = {
    { Hero::SWORDSMAN, "Swordsman", "Melee", AttackClass::MELEE, Passive::BLOODTHIRST, "Bloodthirst", &SWORDSMAN_SHEET,
      { SWORDSMAN_MAX_HEALTH, SWORDSMAN_MAX_HEALTH, SWORDSMAN_SPEED, SWORDSMAN_DODGE, SWORDSMAN_DAMAGE, SWORDSMAN_ATTACK_INTERVAL, PICKUP_RADIUS, SWORDSMAN_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, SWORDSMAN_CRIT_CHANCE, CRIT_DAMAGE, SWORDSMAN_ARMOR, SWORDSMAN_INVULN_TIME },
      { SWORDSMAN_GROWTH_HEALTH, SWORDSMAN_GROWTH_ARMOR, SWORDSMAN_GROWTH_DAMAGE, SWORDSMAN_GROWTH_CRIT, SWORDSMAN_GROWTH_DODGE }, false },
    { Hero::WIZARD, "Wizard", "Caster", AttackClass::RANGED, Passive::ARCANE_MASTERY, "Arcane Mastery", &WIZARD_SHEET,
      { WIZARD_MAX_HEALTH, WIZARD_MAX_HEALTH, WIZARD_SPEED, WIZARD_DODGE, WIZARD_DAMAGE, WIZARD_ATTACK_INTERVAL, PICKUP_RADIUS, WIZARD_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, WIZARD_CRIT_CHANCE, CRIT_DAMAGE, WIZARD_ARMOR, WIZARD_INVULN_TIME },
      { WIZARD_GROWTH_HEALTH, WIZARD_GROWTH_ARMOR, WIZARD_GROWTH_DAMAGE, WIZARD_GROWTH_CRIT, WIZARD_GROWTH_DODGE }, true },
    { Hero::ARCHER, "Archer", "Ranged", AttackClass::RANGED, Passive::EXPLOSIVE_ARROWS, "Explosive Arrows", &ARCHER_SHEET,
      { ARCHER_MAX_HEALTH, ARCHER_MAX_HEALTH, ARCHER_SPEED, ARCHER_DODGE, ARCHER_DAMAGE, ARCHER_ATTACK_INTERVAL, PICKUP_RADIUS, ARCHER_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, ARCHER_CRIT_CHANCE, ARCHER_CRIT_DAMAGE, ARCHER_ARMOR, ARCHER_INVULN_TIME },
      { ARCHER_GROWTH_HEALTH, ARCHER_GROWTH_ARMOR, ARCHER_GROWTH_DAMAGE, ARCHER_GROWTH_CRIT, ARCHER_GROWTH_DODGE }, true },
    { Hero::KNIGHT, "Knight", "Tank", AttackClass::MELEE, Passive::BASTION, "Bastion", &KNIGHT_SHEET,
      { KNIGHT_MAX_HEALTH, KNIGHT_MAX_HEALTH, KNIGHT_SPEED, KNIGHT_DODGE, KNIGHT_DAMAGE, KNIGHT_ATTACK_INTERVAL, PICKUP_RADIUS, KNIGHT_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, KNIGHT_CRIT_CHANCE, CRIT_DAMAGE, KNIGHT_ARMOR, KNIGHT_INVULN_TIME },
      { KNIGHT_GROWTH_HEALTH, KNIGHT_GROWTH_ARMOR, KNIGHT_GROWTH_DAMAGE, KNIGHT_GROWTH_CRIT, KNIGHT_GROWTH_DODGE }, true },
};

const char* PassiveDescription(const Character& character)
{
    switch (character.passive) {
        case Passive::BLOODTHIRST:
            return TextFormat("Hits heal %.2f%% of damage. Each kill +1 Rage; at %d: +%.0f%% damage, +%.0f%% attack speed, +%.0f%% speed, dodge cap %.0f%%.%s",
                              LIFE_STEAL * 100.0f, RAGE_MAX, RAGE_DAMAGE * RAGE_MAX * 100.0f, RAGE_ATTACK_SPEED * RAGE_MAX * 100.0f, RAGE_SPEED * RAGE_MAX * 100.0f,
                              (DODGE_MAX - RAGE_DODGE_CAP * RAGE_MAX) * 100.0f,
                              character.canRegen ? "" : " No regen.");
        case Passive::EXPLOSIVE_ARROWS:
            return TextFormat("Critical arrows explode: %.0f%% damage to enemies nearby. Hits ignore %.0f%% of armor per level, up to %.0f%%.",
                              EXPLOSIVE_ARROW_DAMAGE * 100.0f, ARCHER_PIERCE_PER_LEVEL * 100.0f, ARCHER_PIERCE_MAX * 100.0f);
        case Passive::ARCANE_MASTERY:
            return TextFormat("Spells x%.0f, bolts give %.1f mana. Each foe a spell hits: shield %g x level. Per %.0f mana: +%g%% damage, that spell crits.",
                              ARCANE_MASTERY_SPELLS, ARCANE_MASTERY_MANA, ARCANE_WARD_PER_HIT, ARCANE_RESONANCE_MANA, ARCANE_RESONANCE_DAMAGE * 100.0f);
        case Passive::BASTION:
            return TextFormat("+%.0f%% armor per level. A burning aura that heals per enemy in it, grows with max health.", KNIGHT_GROWTH_ARMOR * 100.0f);
    }
    return "";
}

static void DrawPassiveIcon(Passive passive, Vector2 center, float size)
{
    switch (passive) {
        case Passive::BLOODTHIRST: // blood drop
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
        case Passive::BASTION: // a shield inside its aura
            DrawRing(center, size * 0.36f, size * 0.44f, 0.0f, 360.0f, 32, ORANGE);
            DrawRectangleV({ center.x - size * 0.17f, center.y - size * 0.2f }, { size * 0.34f, size * 0.2f }, LIGHTGRAY);
            DrawTriangle({ center.x - size * 0.17f, center.y - size * 0.01f }, { center.x, center.y + size * 0.26f }, { center.x + size * 0.17f, center.y - size * 0.01f }, LIGHTGRAY);
            break;
    }
}

static const Color RAGE_COLOR = { 230, 60, 60, 255 };
static const float TOOLTIP_WIDTH = 560.0f; // text of the passive's tooltip, pixels
static int DrawWrapped(const char* text, float x, float y, float width, int fontSize, int lineHeight, Color color, bool draw = true);

void DrawPassive(const Character& character, int stacks)
{
    const Rectangle badge = { 330.0f, 20.0f, 48.0f, 48.0f };

    DrawRectangleRec(badge, Fade(BLACK, 0.6f));
    DrawRectangleLinesEx(badge, 2.0f, GOLD);
    DrawPassiveIcon(character.passive, { badge.x + 24.0f, badge.y + 24.0f }, 44.0f);
    if (character.passive == Passive::ARCANE_MASTERY && stacks > 0) { // the Resonance earned so far
        DrawText(TextFormat("+%g%%", ARCANE_RESONANCE_DAMAGE * 100.0f * stacks), (int)(badge.x + badge.width + 8.0f), (int)(badge.y + 14.0f), 20, VIOLET);
    }
    if (character.passive == Passive::BLOODTHIRST) { // the Rage gauge, gold once full; the count is in the stats panel
        const bool full = stacks >= RAGE_MAX;
        const Rectangle gauge = { badge.x + badge.width + 8.0f, badge.y + 26.0f, 130.0f, 12.0f };
        DrawText("RAGE", (int)gauge.x, (int)badge.y + 4, 16, full ? GOLD : RAGE_COLOR);
        DrawRectangleRec(gauge, Fade(BLACK, 0.6f));
        DrawRectangleRec({ gauge.x, gauge.y, gauge.width * stacks / RAGE_MAX, gauge.height }, full ? GOLD : RAGE_COLOR);
        DrawRectangleLinesEx(gauge, 2.0f, WHITE);
    }

    if (!CheckCollisionPointRec(GetMousePosition(), badge)) return;

    const char* title = TextFormat("%s - %s", character.name, character.passiveName);
    const char* text = PassiveDescription(character);
    const float textWidth = std::min((float)MeasureText(text, 20), TOOLTIP_WIDTH); // a long passive wraps
    const float width = std::max((float)MeasureText(title, 20), textWidth) + 20.0f;
    const int lines = DrawWrapped(text, 0.0f, 0.0f, textWidth, 20, 24, WHITE, false);
    const Rectangle box = { badge.x, badge.y + badge.height + 6.0f, width, 36.0f + lines * 24.0f };

    DrawRectangleRec(box, Fade(BLACK, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, GOLD);
    DrawText(title, (int)box.x + 10, (int)box.y + 6, 20, GOLD);
    DrawWrapped(text, box.x + 10, box.y + 32, textWidth, 20, 24, WHITE);
}

// Splits the text at spaces into lines that fit the width. Returns the number of lines; draw false only counts them.
static int DrawWrapped(const char* text, float x, float y, float width, int fontSize, int lineHeight, Color color, bool draw)
{
    char line[256] = "";
    int lines = 0;
    const char* word = text;
    while (*word != '\0') {
        const char* end = word;
        while (*end != '\0' && *end != ' ') end++;

        char candidate[256];
        snprintf(candidate, sizeof candidate, "%s%s%.*s", line, line[0] != '\0' ? " " : "", (int)(end - word), word);
        if (line[0] != '\0' && MeasureText(candidate, fontSize) > width) {
            if (draw) DrawText(line, (int)x, (int)y + lines * lineHeight, fontSize, color);
            lines++;
            snprintf(line, sizeof line, "%.*s", (int)(end - word), word);
        }
        else {
            snprintf(line, sizeof line, "%s", candidate);
        }
        word = *end == ' ' ? end + 1 : end;
    }
    if (line[0] == '\0') return lines;
    if (draw) DrawText(line, (int)x, (int)y + lines * lineHeight, fontSize, color);
    return lines + 1;
}

void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT], const float best[CHARACTER_COUNT], float time)
{
    // The cards share the screen width
    const float gap = 16.0f;
    const float width = (GetScreenWidth() - 40.0f - (CHARACTER_COUNT - 1) * gap) / CHARACTER_COUNT;
    const float height = 470.0f;
    const float x0 = 20.0f;

    DrawMenuTitle("CHOOSE YOUR HERO", 60.0f, 50.0f, GOLD, time, false);

    for (int i = 0; i < CHARACTER_COUNT; i++) {
        const Character& character = CHARACTERS[i];
        const SpriteSheet& sheet = *character.sprite;
        Rectangle card = { x0 + i * (width + gap), 150.0f, width, height };
        if (!CardIntro(card, i, time)) continue;

        DrawRectangleRec(card, Fade(DARKBLUE, 0.85f));
        DrawRectangleLinesEx(card, 2.0f, WHITE);
        DrawText(TextFormat("[%d]  %s", i + 1, character.name), (int)card.x + 16, (int)card.y + 14, 28, WHITE);
        DrawText(character.className, (int)card.x + 16, (int)card.y + 48, 18, LIGHTGRAY);
        if (best[i] > 0.0f) {
            char record[16];
            FormatTime(record, sizeof record, best[i]);
            const char* label = TextFormat("Best %s", record);
            DrawText(label, (int)(card.x + width) - 16 - MeasureText(label, 18), (int)card.y + 48, 18, GOLD);
        }

        // Idle animation, scaled so that both characters look the same height
        const Animation& idle = sheet.animations[(int)PlayerAnimState::IDLE];
        int frame = (int)(GetTime() * 8.0) % idle.frameCount;
        Rectangle src = { frame * sheet.frameWidth, idle.row * sheet.frameHeight, sheet.frameWidth, sheet.frameHeight };
        float scale = sheet.scale * 1.2f;
        Rectangle dest = { card.x + (width - sheet.frameWidth * scale) / 2.0f, card.y + 210.0f - (sheet.hitbox.y + sheet.hitbox.height) * scale, sheet.frameWidth * scale, sheet.frameHeight * scale };
        DrawTexturePro(textures[i], src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);

        DrawPassiveIcon(character.passive, { card.x + 36.0f, card.y + 250.0f }, 40.0f);
        DrawText(character.passiveName, (int)card.x + 66, (int)card.y + 240, 22, GOLD);

        DrawRectangle((int)card.x + 12, (int)card.y + 276, (int)width - 24, 1, Fade(WHITE, 0.4f));
        const char* passive = PassiveDescription(character);
        const int size = DrawWrapped(passive, 0.0f, 0.0f, width - 32, 18, 21, WHITE, false) > 3 ? 16 : 18; // a long passive shrinks to stay above the stats
        DrawWrapped(passive, card.x + 16, card.y + 286, width - 32, size, size + 3, WHITE);

        const Stats& base = character.base;
        DrawText(TextFormat("Health %.0f   Damage %.0f", base.maxHealth, base.attackDamage), (int)card.x + 16, (int)card.y + 372, 16, LIGHTGRAY);
        DrawText(TextFormat("Speed %.0f   Armor %.0f%%", base.speed, base.armor * 100.0f), (int)card.x + 16, (int)card.y + 390, 16, LIGHTGRAY);
        const char* regen = character.canRegen && base.regen > 0.0f ? TextFormat("   Regen %g/s", base.regen) : "";
        DrawText(TextFormat("Dodge %.0f%%   Crit %.0f%%%s", base.dodge * 100.0f, base.critChance * 100.0f, regen), (int)card.x + 16, (int)card.y + 408, 16, LIGHTGRAY);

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
        add(growth.dodge * 100.0f, "  +%.1f%% dodge");
        DrawWrapped(perLevel, card.x + 16, card.y + 432, width - 32, 16, 18, GOLD);
        DrawCardShine(card, i, time);
    }

    const char* keys = TextFormat("Press 1 to %d", CHARACTER_COUNT);
    DrawText(keys, (GetScreenWidth() - MeasureText(keys, 24)) / 2, 636, 24, LIGHTGRAY);
}

void DrawStatsPanel(const Character& character, const Stats& stats, int stacks)
{
    const int count = character.passive == Passive::BLOODTHIRST || character.passive == Passive::EXPLOSIVE_ARROWS ? 16 : 15; // the rows below, passive included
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

    // The Rage of the swordsman is folded into the stats it raises
    const int rage = character.passive == Passive::BLOODTHIRST ? stacks : 0;
    line("Damage", TextFormat("%.0f", stats.attackDamage * (1.0f + RAGE_DAMAGE * rage)));
    line("Attacks/s", TextFormat("%.2f", 1.0f / std::max(ATTACK_INTERVAL_MIN, stats.attackInterval / (1.0f + RAGE_ATTACK_SPEED * rage))));
    line("Crit chance", TextFormat("%.0f%%", stats.critChance * 100.0f));
    line("Crit damage", TextFormat("%.0f%%", stats.critDamage * 100.0f));
    line("Move speed", TextFormat("%.0f", stats.speed * (1.0f + RAGE_SPEED * rage)));
    const float dodgeCap = DODGE_MAX - RAGE_DODGE_CAP * rage;
    line("Dodge", stats.dodge > dodgeCap ? TextFormat("%.0f%% (max)", dodgeCap * 100.0f) : TextFormat("%.0f%%", stats.dodge * 100.0f));
    line("Armor", TextFormat("%.0f%%", stats.armor * 100.0f));
    line("Invulnerability", TextFormat("%.2f s", stats.invulnTime));
    line("Max health", TextFormat("%.0f", stats.maxHealth));
    line("Health/s", character.canRegen ? TextFormat("%.1f", stats.regen) : "none");
    line("Experience", TextFormat("%.0f%%", stats.xpGain * 100.0f));
    line("Pickup range", TextFormat("%.0f", stats.pickupRadius));
    line("Mana/s", TextFormat("%.1f", stats.manaRegen));
    line("Ability speed", TextFormat("%.0f%%", 100.0f / stats.abilityCooldown));

    switch (character.passive) {
        case Passive::BLOODTHIRST:
            line("Life steal", TextFormat("%.2f%%", LIFE_STEAL * 100.0f));
            line("Rage", TextFormat("%d / %d", stacks, RAGE_MAX));
            break;
        case Passive::EXPLOSIVE_ARROWS:
            line("Blast damage", TextFormat("%.0f", stats.attackDamage * EXPLOSIVE_ARROW_DAMAGE));
            line("Armor pierce", TextFormat("%.0f%%", std::min(ARCHER_PIERCE_MAX, ARCHER_PIERCE_PER_LEVEL * stacks) * 100.0f)); // stacks: her level
            break;
        case Passive::ARCANE_MASTERY:   line("Spell damage", TextFormat("x%.0f", ARCANE_MASTERY_SPELLS)); break;
        case Passive::BASTION:          line("Aura", TextFormat("%.0f/s, %.0f px", AuraDamage(stats) / KNIGHT_AURA_TICK, AuraRadius(stats))); break;
    }
}
