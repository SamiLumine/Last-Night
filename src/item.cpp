#include "../include/item.hpp"
#include "../include/ui.hpp"
#include "../include/audio.hpp"
#include <algorithm>
#include <cmath>
#include <iterator>

struct ItemInfo {
    const char* name;
    Color       color; // of the menu box
};

static const ItemInfo ITEMS[] = {
    { "Magnet", { 120, 30, 30, 255 } },
    { "Bomb",   { 60, 60, 70, 255 } },
    { "Shield", { 30, 90, 130, 255 } },
};
static_assert(std::size(ITEMS) == ITEM_COUNT, "one line per item");
static_assert(ITEM_COUNT >= UPGRADE_CHOICES, "not enough items to choose from");

void RollItems(Run& run)
{
    int items[ITEM_COUNT];
    for (int i = 0; i < ITEM_COUNT; i++) items[i] = i;

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        std::swap(items[i], items[GetRandomValue(i, ITEM_COUNT - 1)]);
        run.choices[i] = items[i];
    }
}

void ApplyItem(Item item, Combat& combat, EnemyPool& enemies, Player& player)
{
    switch (item) {
        case Item::MAGNET:
            for (Gem& gem : combat.gems) {
                if (!gem.active) continue;
                gem.active = false;
                player.AddXp((float)gem.xp);
            }
            PlaySfx(Sfx::PICKUP);
            break;
        case Item::BOMB: {
            // The camera follows the player: the screen spans half its width on each side
            Rectangle box = player.getHitbox();
            float center = box.x + box.width / 2.0f;
            float reach = GetScreenWidth() / 2.0f;
            float damage = player.getStats().attackDamage * BOMB_DAMAGE;

            for (Enemy& enemy : enemies.enemies) {
                if (enemy.active && fabsf(enemy.position.x - center) <= reach + enemy.radius) DamageEnemy(combat, player, enemy, damage);
            }
            combat.flash = BOMB_FLASH_TIME;
            PlaySfx(Sfx::EXPLOSION);
            break;
        }
        case Item::SHIELD:
            player.AddShield();
            break;
        case Item::COUNT:
            break;
    }
}

// Drawn in a square of the given size centered on center
static void DrawItemIcon(Item item, Vector2 center, float size)
{
    auto at = [&](float px, float py) { return Vector2{ center.x + (px - 0.5f) * size, center.y + (py - 0.5f) * size }; };

    switch (item) {
        case Item::MAGNET:
            DrawRing(at(0.50f, 0.45f), size * 0.20f, size * 0.38f, 0.0f, 180.0f, 24, RED);
            DrawRectangleV(at(0.12f, 0.20f), { size * 0.18f, size * 0.25f }, RED);
            DrawRectangleV(at(0.70f, 0.20f), { size * 0.18f, size * 0.25f }, RED);
            DrawRectangleV(at(0.12f, 0.08f), { size * 0.18f, size * 0.12f }, LIGHTGRAY);
            DrawRectangleV(at(0.70f, 0.08f), { size * 0.18f, size * 0.12f }, LIGHTGRAY);
            break;
        case Item::BOMB:
            DrawCircleV(at(0.45f, 0.58f), size * 0.34f, BLACK);
            DrawCircleV(at(0.35f, 0.48f), size * 0.08f, GRAY);
            DrawLineEx(at(0.62f, 0.30f), at(0.78f, 0.14f), size * 0.07f, BEIGE);
            DrawCircleV(at(0.80f, 0.12f), size * 0.08f, ORANGE);
            break;
        case Item::SHIELD:
            DrawCircleV(at(0.50f, 0.50f), size * 0.40f, Fade(SKYBLUE, 0.35f));
            DrawRing(at(0.50f, 0.50f), size * 0.34f, size * 0.42f, 0.0f, 360.0f, 32, SKYBLUE);
            DrawCircleV(at(0.38f, 0.36f), size * 0.08f, WHITE);
            break;
        case Item::COUNT:
            break;
    }
}

static const char* ItemText(Item item, const Player& player)
{
    switch (item) {
        case Item::MAGNET: return "Collects every crystal on the ground";
        case Item::BOMB:   return TextFormat("Hits every enemy on screen for %.0f damage", player.getStats().attackDamage * BOMB_DAMAGE);
        case Item::SHIELD: {
            int owned = player.getShields();
            if (owned == 0) return TextFormat("Blocks a whole hit every %.0f s", SHIELD_COOLDOWN);
            return TextFormat("Blocks a whole hit every %.1f s instead of %.1f s", SHIELD_COOLDOWN / (owned + 1), SHIELD_COOLDOWN / owned);
        }
        case Item::COUNT: break;
    }
    return "";
}

void DrawItemMenu(const Run& run, const Player& player, float time)
{
    const float width = 640.0f;
    const float height = 80.0f;
    const float x = (GetScreenWidth() - width) / 2.0f;

    DrawMenuTitle("CHEST", 180.0f, 60.0f, GOLD, time, true);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        Item item = (Item)run.choices[i];
        Rectangle box = { x, 280.0f + i * (height + 20.0f), width, height };
        if (!CardIntro(box, i, time)) continue;

        DrawRectangleRec(box, Fade(ITEMS[(int)item].color, 0.85f));
        DrawRectangleLinesEx(box, 2.0f, GOLD);
        DrawItemIcon(item, { box.x + 44.0f, box.y + height / 2.0f }, height - 24.0f);
        DrawText(TextFormat("[%d]  %s", i + 1, ITEMS[(int)item].name), (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(ItemText(item, player), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }
}

const char* ItemName(Item item)
{
    return ITEMS[(int)item].name;
}
