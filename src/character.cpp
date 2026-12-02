#include "../include/character.hpp"
#include <algorithm>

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

// maxHealth, currentHealth, speed, dodge, attackDamage, attackInterval, pickupRadius, regen, xpGain,
// maxMana, currentMana, manaRegen, abilityCooldown, critChance, critDamage
const Character CHARACTERS[CHARACTER_COUNT] = {
    { "Swordsman", "Melee", AttackClass::MELEE, Passive::LIFE_STEAL, "Life Steal", &SWORDSMAN_SHEET,
      { PLAYER_MAX_HEALTH, PLAYER_MAX_HEALTH, PLAYER_SPEED, 0.0f, PLAYER_DAMAGE, ATTACK_INTERVAL, PICKUP_RADIUS, 0.0f, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, CRIT_CHANCE, CRIT_DAMAGE } },
    { "Wizard", "Ranged", AttackClass::RANGED, Passive::ARCANE_BURST, "Arcane Burst", &WIZARD_SHEET,
      { PLAYER_MAX_HEALTH, PLAYER_MAX_HEALTH, PLAYER_SPEED, 0.0f, WIZARD_DAMAGE, WIZARD_ATTACK_INTERVAL, PICKUP_RADIUS, 0.0f, 1.0f,
        PLAYER_MAX_MANA, PLAYER_MAX_MANA, PLAYER_MANA_REGEN, 1.0f, WIZARD_CRIT_CHANCE, CRIT_DAMAGE } },
};

float LifeStealHeal(const Stats& stats)
{
    (void)stats; // shortcut: a flat amount for now, the stats are there for a future scaling
    return LIFE_STEAL;
}

const char* PassiveDescription(const Character& character, const Stats& stats)
{
    switch (character.passive) {
        case Passive::LIFE_STEAL:
            return TextFormat("Each kill heals %.1f health.", LifeStealHeal(stats));
        case Passive::ARCANE_BURST:
            return TextFormat("Critical bolts explode: %.0f%% damage to enemies nearby.", ARCANE_BURST_DAMAGE * 100.0f);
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
        case Passive::ARCANE_BURST: // star burst
            DrawPoly(center, 4, size * 0.42f, 0.0f, VIOLET);
            DrawPoly(center, 4, size * 0.42f, 45.0f, VIOLET);
            DrawCircleV(center, size * 0.16f, WHITE);
            break;
    }
}

void DrawPassive(const Character& character, const Stats& stats)
{
    const Rectangle badge = { 330.0f, 20.0f, 48.0f, 48.0f };

    DrawRectangleRec(badge, Fade(BLACK, 0.6f));
    DrawRectangleLinesEx(badge, 2.0f, GOLD);
    DrawPassiveIcon(character.passive, { badge.x + 24.0f, badge.y + 24.0f }, 44.0f);

    if (!CheckCollisionPointRec(GetMousePosition(), badge)) return;

    const char* title = TextFormat("%s - %s", character.name, character.passiveName);
    const char* text = PassiveDescription(character, stats);
    const float width = (float)std::max(MeasureText(title, 20), MeasureText(text, 20)) + 20.0f;
    const Rectangle box = { badge.x, badge.y + badge.height + 6.0f, width, 58.0f };

    DrawRectangleRec(box, Fade(BLACK, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, GOLD);
    DrawText(title, (int)box.x + 10, (int)box.y + 6, 20, GOLD);
    DrawText(text, (int)box.x + 10, (int)box.y + 32, 20, WHITE);
}

void DrawCharacterSelect(const Texture2D textures[CHARACTER_COUNT])
{
    const float width = 460.0f;
    const float height = 430.0f;
    const float gap = 40.0f;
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
        const char* text = PassiveDescription(character, character.base);
        int length = (int)TextLength(text);
        int split = length;
        for (int k = length / 2; k < length; k++) {
            if (text[k] == ' ') { split = k; break; }
        }

        DrawRectangle((int)card.x + 16, (int)card.y + 318, (int)width - 32, 1, Fade(WHITE, 0.4f));
        DrawText(TextFormat("%.*s", split, text), (int)card.x + 20, (int)card.y + 330, 20, WHITE);
        if (split < length) DrawText(text + split + 1, (int)card.x + 20, (int)card.y + 356, 20, WHITE);
    }

    DrawText("Press 1 or 2", (GetScreenWidth() - MeasureText("Press 1 or 2", 24)) / 2, 620, 24, LIGHTGRAY);
}
