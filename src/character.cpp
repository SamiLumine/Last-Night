#include "../include/character.hpp"
#include "../include/run.hpp"
#include "../include/ui.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iterator>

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
// maxMana, currentMana, manaRegen, abilityCooldown, critChance, critDamage, armor, invulnTime, dodgeMax, critChanceMax, critDamageMax
const Character CHARACTERS[CHARACTER_COUNT] = {
    { Hero::SWORDSMAN, "Swordsman", "Melee", AttackClass::MELEE, Passive::BLOODTHIRST, "Bloodthirst", &SWORDSMAN_SHEET,
      { SWORDSMAN_MAX_HEALTH, SWORDSMAN_MAX_HEALTH, SWORDSMAN_SPEED, SWORDSMAN_DODGE, SWORDSMAN_DAMAGE, SWORDSMAN_ATTACK_INTERVAL, PICKUP_RADIUS, SWORDSMAN_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, SWORDSMAN_CRIT_CHANCE, CRIT_DAMAGE, SWORDSMAN_ARMOR, SWORDSMAN_INVULN_TIME,
        SWORDSMAN_DODGE_MAX, SWORDSMAN_CRIT_CHANCE_MAX, SWORDSMAN_CRIT_DAMAGE_MAX },
      { SWORDSMAN_GROWTH_HEALTH, SWORDSMAN_GROWTH_ARMOR, SWORDSMAN_GROWTH_DAMAGE, SWORDSMAN_GROWTH_CRIT, SWORDSMAN_GROWTH_DODGE }, false, MELEE_REACH },
    { Hero::WIZARD, "Wizard", "Caster", AttackClass::RANGED, Passive::ARCANE_MASTERY, "Arcane Mastery", &WIZARD_SHEET,
      { WIZARD_MAX_HEALTH, WIZARD_MAX_HEALTH, WIZARD_SPEED, WIZARD_DODGE, WIZARD_DAMAGE, WIZARD_ATTACK_INTERVAL, PICKUP_RADIUS, WIZARD_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, WIZARD_CRIT_CHANCE, CRIT_DAMAGE, WIZARD_ARMOR, WIZARD_INVULN_TIME,
        WIZARD_DODGE_MAX, WIZARD_CRIT_CHANCE_MAX, WIZARD_CRIT_DAMAGE_MAX },
      { WIZARD_GROWTH_HEALTH, WIZARD_GROWTH_ARMOR, WIZARD_GROWTH_DAMAGE, WIZARD_GROWTH_CRIT, WIZARD_GROWTH_DODGE }, true, 0.0f },
    { Hero::ARCHER, "Archer", "Ranged", AttackClass::RANGED, Passive::EXPLOSIVE_ARROWS, "Explosive Arrows", &ARCHER_SHEET,
      { ARCHER_MAX_HEALTH, ARCHER_MAX_HEALTH, ARCHER_SPEED, ARCHER_DODGE, ARCHER_DAMAGE, ARCHER_ATTACK_INTERVAL, PICKUP_RADIUS, ARCHER_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, ARCHER_CRIT_CHANCE, ARCHER_CRIT_DAMAGE, ARCHER_ARMOR, ARCHER_INVULN_TIME,
        ARCHER_DODGE_MAX, ARCHER_CRIT_CHANCE_MAX, ARCHER_CRIT_DAMAGE_MAX },
      { ARCHER_GROWTH_HEALTH, ARCHER_GROWTH_ARMOR, ARCHER_GROWTH_DAMAGE, ARCHER_GROWTH_CRIT, ARCHER_GROWTH_DODGE }, true, 0.0f },
    { Hero::KNIGHT, "Knight", "Tank", AttackClass::MELEE, Passive::BASTION, "Bastion", &KNIGHT_SHEET,
      { KNIGHT_MAX_HEALTH, KNIGHT_MAX_HEALTH, KNIGHT_SPEED, KNIGHT_DODGE, KNIGHT_DAMAGE, KNIGHT_ATTACK_INTERVAL, PICKUP_RADIUS, KNIGHT_REGEN, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, KNIGHT_CRIT_CHANCE, CRIT_DAMAGE, KNIGHT_ARMOR, KNIGHT_INVULN_TIME,
        KNIGHT_DODGE_MAX, KNIGHT_CRIT_CHANCE_MAX, KNIGHT_CRIT_DAMAGE_MAX },
      { KNIGHT_GROWTH_HEALTH, KNIGHT_GROWTH_ARMOR, KNIGHT_GROWTH_DAMAGE, KNIGHT_GROWTH_CRIT, KNIGHT_GROWTH_DODGE }, true, KNIGHT_MELEE_REACH },
};

const char* PassiveDescription(const Character& character)
{
    switch (character.passive) {
        case Passive::BLOODTHIRST:
            return TextFormat("Hits heal %.2f%% of damage. Each kill +1 Rage; at %d: +%.0f%% damage, +%.0f%% attack speed, +%.0f%% speed, dodge cap %.0f%%.%s",
                              LIFE_STEAL * 100.0f, RAGE_MAX, RAGE_DAMAGE * RAGE_MAX * 100.0f, RAGE_ATTACK_SPEED * RAGE_MAX * 100.0f, RAGE_SPEED * RAGE_MAX * 100.0f,
                              (SWORDSMAN_DODGE_MAX - RAGE_DODGE_CAP * RAGE_MAX) * 100.0f,
                              character.canRegen ? "" : " No regen.");
        case Passive::EXPLOSIVE_ARROWS:
            return TextFormat("Critical arrows explode for %.0f%% damage nearby and cut spell cooldowns by %.1f s. Hits ignore %.1f%% of armor per level, up to %.0f%%.",
                              EXPLOSIVE_ARROW_DAMAGE * 100.0f, ARCHER_CRIT_COOLDOWN, ARCHER_PIERCE_PER_LEVEL * 100.0f, ARCHER_PIERCE_MAX * 100.0f);
        case Passive::ARCANE_MASTERY:
            return TextFormat("Spells x%.0f, bolts give %.1f mana. Each mana spent heals %.1f%% max health. Each foe a spell hits: shield %g x level. Per %.0f mana: +%g%% damage, that spell crits.",
                              ARCANE_MASTERY_SPELLS, ARCANE_MASTERY_MANA, WIZARD_MANA_HEAL * 100.0f, ARCANE_WARD_PER_HIT, ARCANE_RESONANCE_MANA, ARCANE_RESONANCE_DAMAGE * 100.0f);
        case Passive::BASTION:
            return TextFormat("+%.0f%% armor per level. A burning aura that heals per enemy in it, grows with max health.", KNIGHT_GROWTH_ARMOR * 100.0f);
    }
    return "";
}

void PassiveDetails(const Character& character, char* out, size_t size)
{
    switch (character.passive) {
        case Passive::BLOODTHIRST:
            snprintf(out, size, "Life steal: every hit, spells included, heals %.2f%% of the damage dealt. Rage: each kill adds a stack kept for the run, up to %d. "
                                "Each stack gives +%.3f%% damage, +%.3f%% attack speed and +%.2f%% move speed: +%.0f%%, +%.0f%% and +%.0f%% when full. "
                                "In exchange, each stack lowers his dodge cap, from %.0f%% to %.0f%%. Only %.2f s of invulnerability after a hit, and no health regen.",
                     LIFE_STEAL * 100.0f, RAGE_MAX, RAGE_DAMAGE * 100.0f, RAGE_ATTACK_SPEED * 100.0f, RAGE_SPEED * 100.0f,
                     RAGE_DAMAGE * RAGE_MAX * 100.0f, RAGE_ATTACK_SPEED * RAGE_MAX * 100.0f, RAGE_SPEED * RAGE_MAX * 100.0f,
                     SWORDSMAN_DODGE_MAX * 100.0f, (SWORDSMAN_DODGE_MAX - RAGE_DODGE_CAP * RAGE_MAX) * 100.0f, SWORDSMAN_INVULN_TIME);
            return;
        case Passive::EXPLOSIVE_ARROWS:
            snprintf(out, size, "A critical arrow explodes: %.0f%% damage to the foes within %.0f px of its target, and her spell cooldowns lose %.1f s. "
                                "Her hits, spells included, ignore %.1f%% of enemy armor per level, up to %.0f%% at level %.0f. "
                                "Critical hits deal %.0f%% from the start, and she dodges %.1f%% more each level.",
                     EXPLOSIVE_ARROW_DAMAGE * 100.0f, EXPLOSIVE_ARROW_RADIUS, ARCHER_CRIT_COOLDOWN, ARCHER_PIERCE_PER_LEVEL * 100.0f, ARCHER_PIERCE_MAX * 100.0f,
                     ARCHER_PIERCE_MAX / ARCHER_PIERCE_PER_LEVEL, ARCHER_CRIT_DAMAGE * 100.0f, ARCHER_GROWTH_DODGE * 100.0f);
            return;
        case Passive::ARCANE_MASTERY:
            snprintf(out, size, "His spells deal x%.0f damage, and each bolt that hits gives back %.1f mana. Each point of mana spent on a spell heals him %.1f%% of his max health. "
                                "Arcane Ward: each foe touched by the first hit of a spell adds a shield of %g x his level, up to %.0f%% of his max health; it fades %.0f s after the last. "
                                "Resonance: every %.0f mana spent on spells adds +%.1f%% to all his damage for the run, and the spell that earns it crits on every hit. He starts with Arcane Ray.",
                     ARCANE_MASTERY_SPELLS, ARCANE_MASTERY_MANA, WIZARD_MANA_HEAL * 100.0f, ARCANE_WARD_PER_HIT, ARCANE_WARD_MAX * 100.0f, ARCANE_WARD_TIME,
                     ARCANE_RESONANCE_MANA, ARCANE_RESONANCE_DAMAGE * 100.0f);
            return;
        case Passive::BASTION:
            snprintf(out, size, "+%.0f%% armor per level, up to %.0f%%. A burning aura hits every foe in it each %.1f s for %.0f%% of his max health; "
                                "its radius is %.0f px plus %.1f px per point of max health, up to %.0f px. "
                                "It heals him %.2f%% of his max health per second for each foe inside, %d counted at most.",
                     KNIGHT_GROWTH_ARMOR * 100.0f, ARMOR_MAX * 100.0f, KNIGHT_AURA_TICK, KNIGHT_AURA_DAMAGE_PER_HEALTH * 100.0f,
                     KNIGHT_AURA_RADIUS, KNIGHT_AURA_RADIUS_PER_HEALTH, KNIGHT_AURA_RADIUS_MAX, KNIGHT_AURA_HEAL * 100.0f, KNIGHT_AURA_HEAL_ENEMIES);
            return;
    }
    if (size > 0) out[0] = '\0';
}

// In the order of Passive. RPG Ability Icons Collection by frosty_rabbid, CC0, 24x24 pixels
static const char* PASSIVE_ICON_PATHS[] = { "bloodthirst", "explosive-arrows", "arcane-mastery", "bastion" };
static_assert(std::size(PASSIVE_ICON_PATHS) == (size_t)Passive::BASTION + 1, "one icon per passive");
static Texture2D passiveIcons[std::size(PASSIVE_ICON_PATHS)] = {};

void PassiveIconsLoad()
{
    for (size_t i = 0; i < std::size(PASSIVE_ICON_PATHS); i++) passiveIcons[i] = LoadIcon(PASSIVE_ICON_PATHS[i]);
}

void PassiveIconsUnload()
{
    for (Texture2D& icon : passiveIcons) UnloadTexture(icon);
}

// Twice the icon's size, its top left corner at corner: whole pixels keep the pixel art sharp
void DrawPassiveIcon(Passive passive, Vector2 corner)
{
    DrawTextureEx(passiveIcons[(int)passive], corner, 0.0f, 2.0f, WHITE);
}

static const Color RAGE_COLOR = { 230, 60, 60, 255 };
static const float TOOLTIP_WIDTH = 560.0f; // text of the passive's tooltip, pixels

void DrawPassive(const Character& character, int stacks)
{
    const Rectangle badge = { 330.0f, 20.0f, 48.0f, 48.0f };

    DrawPassiveIcon(character.passive, { badge.x, badge.y }); // 48 pixels, as the badge
    DrawRectangleLinesEx(badge, 2.0f, GOLD);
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

void DrawCharacterIdle(const Character& character, const Texture2D& texture, Vector2 feet, float scale)
{
    const SpriteSheet& sheet = *character.sprite;
    const Animation& idle = sheet.animations[(int)PlayerAnimState::IDLE];
    int frame = (int)(GetTime() * 8.0) % idle.frameCount;
    Rectangle src = { frame * sheet.frameWidth, idle.row * sheet.frameHeight, sheet.frameWidth, sheet.frameHeight };
    float s = sheet.scale * scale;
    Rectangle dest = { feet.x - sheet.frameWidth * s / 2.0f, feet.y - (sheet.hitbox.y + sheet.hitbox.height) * s, sheet.frameWidth * s, sheet.frameHeight * s };
    DrawTexturePro(texture, src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
}

void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT], const float best[CHARACTER_COUNT], int selected, float time)
{
    // The cards share the screen width
    const float gap = 16.0f;
    const float width = (GetScreenWidth() - 40.0f - (CHARACTER_COUNT - 1) * gap) / CHARACTER_COUNT;
    const float height = 470.0f;
    const float x0 = 20.0f;

    DrawMenuTitle("CHOOSE YOUR HERO", 60.0f, 50.0f, GOLD, time, false);

    for (int i = 0; i < CHARACTER_COUNT; i++) {
        const Character& character = CHARACTERS[i];
        Rectangle card = { x0 + i * (width + gap), 150.0f, width, height };
        if (!CardIntro(card, i, time)) continue;
        const bool chosen = i == selected;
        if (chosen) card.y -= 10.0f; // the highlighted card stands out

        DrawRectangleRec(card, chosen ? Color{ 30, 50, 110, 235 } : Fade(DARKBLUE, 0.85f));
        DrawRectangleLinesEx(card, chosen ? 3.0f : 2.0f, chosen ? GOLD : Fade(WHITE, 0.5f));
        DrawText(TextFormat("[%d]  %s", i + 1, character.name), (int)card.x + 16, (int)card.y + 14, 28, WHITE);
        DrawText(character.className, (int)card.x + 16, (int)card.y + 48, 18, LIGHTGRAY);
        if (best[i] > 0.0f) {
            char record[16];
            FormatTime(record, sizeof record, best[i]);
            const char* label = TextFormat("Best %s", record);
            DrawText(label, (int)(card.x + width) - 16 - MeasureText(label, 18), (int)card.y + 48, 18, GOLD);
        }

        DrawCharacterIdle(character, textures[i], { card.x + width / 2.0f, card.y + 210.0f }, 1.2f);

        DrawPassiveIcon(character.passive, { card.x + 12.0f, card.y + 226.0f });
        DrawText(character.passiveName, (int)card.x + 66, (int)card.y + 240, 22, GOLD);

        DrawRectangle((int)card.x + 12, (int)card.y + 276, (int)width - 24, 1, Fade(WHITE, 0.4f));
        const char* passive = PassiveDescription(character);
        const float room = 86.0f; // up to the stats
        int size = 18; // a long passive shrinks to stay above the stats
        while (size > 12 && DrawWrapped(passive, 0.0f, 0.0f, width - 32, size, size + 3, WHITE, false) * (size + 3.0f) > room) size -= 2;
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
        if (!chosen) DrawRectangleRec(card, Fade(BLACK, 0.25f)); // the others step back
        DrawCardShine(card, i, time);
    }

    const char* keys = TextFormat("Left / Right: choose    Enter: start    1 to %d: start at once", CHARACTER_COUNT);
    DrawText(keys, (GetScreenWidth() - MeasureText(keys, 22)) / 2, 640, 22, LIGHTGRAY);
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
    const float dodgeCap = stats.dodgeMax - RAGE_DODGE_CAP * rage;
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
