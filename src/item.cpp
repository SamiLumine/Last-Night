#include "../include/item.hpp"
#include "../include/ui.hpp"
#include "../include/audio.hpp"
#include <algorithm>
#include <cmath>
#include <iterator>

struct ItemInfo {
    const char* name;
    Color       color; // of the menu box
    const char* icon;  // in assets/icons/
};

static const ItemInfo ITEMS[] = {
    { "Bomb",      { 60, 60, 70, 255 },   "bomb" },
    { "Shield",    { 30, 90, 130, 255 },  "shield" },
    { "Elixir",    { 30, 110, 60, 255 },  "elixir" },
    { "Whetstone", { 120, 30, 30, 255 },  "whetstone" },
    { "Hourglass", { 90, 70, 30, 255 },   "hourglass" },
};
static_assert(std::size(ITEMS) == ITEM_COUNT, "one line per item");
static Texture2D itemIcons[ITEM_COUNT] = {}; // empty until ItemIconsLoad, as in the simulator

void ItemIconsLoad()
{
    for (int i = 0; i < ITEM_COUNT; i++) itemIcons[i] = LoadIcon(ITEMS[i].icon);
}

void ItemIconsUnload()
{
    for (Texture2D& icon : itemIcons) UnloadTexture(icon);
}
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
        case Item::ELIXIR: {
            Stats stats = player.getStats();
            float gain = stats.maxHealth * ELIXIR_HEALTH;
            stats.maxHealth += gain;
            stats.currentHealth += gain; // as a Vitality upgrade
            player.setStats(stats);
            break;
        }
        case Item::WHETSTONE:
            player.AddWhetstone();
            break;
        case Item::HOURGLASS: {
            Stats stats = player.getStats();
            stats.abilityCooldown = std::max(COOLDOWN_MIN, stats.abilityCooldown * HOURGLASS_COOLDOWN);
            player.setStats(stats);
            break;
        }
        case Item::COUNT:
            break;
    }
}

bool DrawKeptItems(const Player& player, Vector2 corner)
{
    const float size = 48.0f;
    const struct { Item item; int count; } kept[] = { { Item::SHIELD, player.getShields() }, { Item::WHETSTONE, player.getWhetstones() } };
    float x = corner.x;
    for (const auto& k : kept) {
        if (k.count == 0) continue;
        DrawPixelIcon(itemIcons[(int)k.item], { x + size / 2.0f, corner.y + size / 2.0f }, 2, WHITE);
        DrawIconCount(k.count, { x + size, corner.y + size });
        x += size + 6.0f;
    }
    return x > corner.x;
}

static const char* ItemText(Item item, const Player& player)
{
    switch (item) {
        case Item::BOMB:   return TextFormat("Hits every enemy on screen for %.0f damage", player.getStats().attackDamage * BOMB_DAMAGE);
        case Item::SHIELD: {
            int owned = player.getShields();
            if (owned == 0) return TextFormat("Blocks a whole hit every %.0f s", SHIELD_COOLDOWN);
            return TextFormat("Blocks a whole hit every %.1f s instead of %.1f s", SHIELD_COOLDOWN / (owned + 1), SHIELD_COOLDOWN / owned);
        }
        case Item::ELIXIR:
            return TextFormat("+%.0f max health, healed at once", player.getStats().maxHealth * ELIXIR_HEALTH);
        case Item::WHETSTONE:
            return TextFormat("+%.0f%% damage to elites and bosses (+%.0f%% in all)", WHETSTONE_DAMAGE * 100.0f, WHETSTONE_DAMAGE * (player.getWhetstones() + 1) * 100.0f);
        case Item::HOURGLASS: {
            float cooldown = player.getStats().abilityCooldown;
            if (cooldown <= COOLDOWN_MIN) return "Ability cooldowns are already at their shortest";
            return TextFormat("Ability cooldowns -%.0f%%", (1.0f - std::max(COOLDOWN_MIN, cooldown * HOURGLASS_COOLDOWN) / cooldown) * 100.0f);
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
        DrawPixelIcon(itemIcons[(int)item], { box.x + 44.0f, box.y + height / 2.0f }, 3, WHITE);
        DrawText(TextFormat("[%d]  %s", i + 1, ITEMS[(int)item].name), (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(ItemText(item, player), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }
}

const char* ItemName(Item item)
{
    return ITEMS[(int)item].name;
}
