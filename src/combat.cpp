#include "../include/combat.hpp"
#include "../include/audio.hpp"
#include "../include/vfx.hpp"
#include <algorithm>
#include <cmath>
#include <iterator>
#include "raymath.h"

// One shot at the nearest enemy, or a volley at the nearest ones while the archer flies. Returns false when there was nothing to shoot at
static bool FireAtNearest(Combat& combat, const EnemyPool& enemies, Player& player, Vector2 origin)
{
    const int volley = player.isGliding() ? FLIGHT_TARGETS : 1;
    const Enemy* targets[FLIGHT_TARGETS] = {};
    int count = 0;
    for (; count < volley; count++) { // the nearest not picked yet, each time
        float best = ATTACK_RANGE;
        for (const Enemy& enemy : enemies.enemies) {
            float distance = Vector2Distance(origin, enemy.position);
            if (enemy.active && distance <= best && std::find(targets, targets + count, &enemy) == targets + count) {
                best = distance;
                targets[count] = &enemy;
            }
        }
        if (!targets[count]) break;
    }

    const bool arrow = player.getCharacter().hero == Hero::ARCHER;
    int fired = 0;
    Vector2 first = {};
    for (int i = 0; i < count; i++) {
        Projectile* slot = std::find_if(std::begin(combat.projectiles), std::end(combat.projectiles), [](const Projectile& p) { return !p.active; });
        if (slot == std::end(combat.projectiles)) break;

        // An enemy exactly on the player has no direction: any one hits it
        Vector2 direction = Vector2Normalize(Vector2Subtract(targets[i]->position, origin));
        if (Vector2LengthSqr(direction) == 0.0f) direction = { 1.0f, 0.0f };
        if (fired++ == 0) first = direction;
        *slot = { origin, Vector2Scale(direction, PROJECTILE_SPEED), PROJECTILE_LIFETIME, true, arrow };
    }
    if (fired == 0) return false;

    PlaySfx(arrow ? Sfx::ARROW : Sfx::ORB);
    player.PlayAction(PlayerAnimState::ATTACK1, first.x < 0.0f, std::min(arrow ? ARCHER_SHOT_TIME : WIZARD_CAST_TIME, player.AttackInterval()));
    return true;
}

static void DropGem(Combat& combat, Vector2 position, int xp)
{
    Gem* nearest = nullptr;

    for (Gem& gem : combat.gems) {
        if (!gem.active) {
            gem = { position, xp, true };
            return;
        }
        if (!nearest || Vector2Distance(gem.position, position) < Vector2Distance(nearest->position, position)) nearest = &gem;
    }

    // Pool full: no XP is lost, the nearest gem absorbs it
    nearest->xp += xp;
}

static void DropChest(Combat& combat, Vector2 position)
{
    for (Chest& chest : combat.chests) {
        if (chest.active) continue;
        chest = { position, true };
        return;
    }
    combat.chestsFound++; // pool full: no chest is lost
}

static void AddPopup(Combat& combat, const Enemy& enemy, float damage, bool killed, bool crit)
{
    Popup* slot = nullptr;

    // Same enemy hit again: the number grows instead of adding another one
    for (Popup& popup : combat.popups) {
        if (popup.active && popup.target == &enemy && popup.age <= POPUP_MERGE_TIME) slot = &popup;
    }

    if (!slot) {
        // Free slot, or the oldest number when the pool is full
        slot = &combat.popups[0];
        for (Popup& popup : combat.popups) {
            if (!popup.active) { slot = &popup; break; }
            if (popup.age > slot->age) slot = &popup;
        }
        *slot = {};
        slot->active = true;
    }

    slot->position = { enemy.position.x, enemy.position.y - enemy.radius };
    slot->target = killed ? nullptr : &enemy; // the slot of a dead enemy gets reused
    slot->amount += damage;
    slot->age = 0.0f;
    slot->hits++;
    slot->killed = killed;
    slot->crit = slot->crit || crit;
}

bool DamageEnemy(Combat& combat, Player& player, Enemy& enemy, float damage, bool critical)
{
    const Stats stats = player.getStats();
    bool crit = critical || GetRandomValue(0, 999) < (int)(stats.critChance * 1000.0f);
    if (crit) damage *= player.CritDamage();
    if (player.getCharacter().passive == Passive::ARCANE_MASTERY) damage *= 1.0f + ARCANE_RESONANCE_DAMAGE * player.getResonance();
    damage *= 1.0f + RAGE_DAMAGE * player.getRage(); // the swordsman's Bloodthirst, 0 for the others
    damage *= player.RetributionBonus(); // the knight's, 1 for the others
    if (enemy.rank != Rank::NORMAL) damage *= 1.0f + WHETSTONE_DAMAGE * player.getWhetstones();
    float armor = enemy.armor * (1.0f - player.ArmorPierce()) * (enemy.shred > 0.0f ? 1.0f - SHRED_ARMOR : 1.0f);
    damage *= (1.0f - armor) * (1.0f - enemy.reduction); // before the life steal: it heals what really lands

    player.OnHit(damage); // the whole damage counts, overkill included
    player.CountHit(damage, std::min(damage, std::max(0.0f, enemy.health)), enemy.health > 0.0f && enemy.health <= damage);
    enemy.health -= damage;
    enemy.flash = ENEMY_FLASH_TIME;
    enemy.hurt = ENEMY_HURT_TIME;
    AddPopup(combat, enemy, damage, enemy.health <= 0.0f, crit);

    PlaySfx(enemy.health <= 0.0f ? Sfx::ENEMY_DEATH : Sfx::ENEMY_HIT);
    if (enemy.health <= 0.0f) {
        enemy.active = false;
        enemy.dying = ENEMY_DEATH_TIME; // only drawn from now on
        player.CountKill(enemy.rank == Rank::ELITE, enemy.rank == Rank::BOSS, ENEMY_TYPES[enemy.type].movement == Movement::SUMMON);
        if (enemy.xp > 0) DropGem(combat, enemy.position, enemy.xp); // summoned bats leave nothing
        if (enemy.rank != Rank::NORMAL) DropChest(combat, enemy.position);
    }
    return crit;
}

// Passive of the archer: hurts every other enemy around the one hit
static void ExplodeArrow(Combat& combat, EnemyPool& enemies, Player& player, const Enemy& target)
{
    Vector2 center = target.position;
    float damage = player.getStats().attackDamage * EXPLOSIVE_ARROW_DAMAGE;
    PlaySfx(Sfx::EXPLOSION);

    for (Enemy& enemy : enemies.enemies) {
        if (&enemy == &target || !enemy.active || !CheckCollisionCircles(center, EXPLOSIVE_ARROW_RADIUS, enemy.position, enemy.radius)) continue;
        DamageEnemy(combat, player, enemy, damage); // a critical blast does not explode again
    }

    Burst* slot = std::find_if(std::begin(combat.bursts), std::end(combat.bursts), [](const Burst& b) { return !b.active; });
    if (slot != std::end(combat.bursts)) *slot = { center, 0.0f, true };
}

// Hits every enemy on the side of the nearest one. Returns false when nobody is in reach.
static bool SwingAtNearest(Combat& combat, EnemyPool& enemies, Player& player, Vector2 center)
{
    const float reach = player.getCharacter().meleeReach;
    const float height = MELEE_TOP + MELEE_BOTTOM;
    const float width = reach + MELEE_BACK;
    const Rectangle areas[2] = {
        { center.x - MELEE_BACK, center.y - MELEE_TOP, width, height }, // right
        { center.x - reach,      center.y - MELEE_TOP, width, height }, // left
    };

    int side = -1;
    float best = 0.0f;

    for (const Enemy& enemy : enemies.enemies) {
        int enemySide = enemy.position.x < center.x ? 1 : 0;
        if (!enemy.active || !CheckCollisionCircleRec(enemy.position, enemy.radius, areas[enemySide])) continue;

        float distance = Vector2Distance(center, enemy.position);
        if (side < 0 || distance < best) {
            best = distance;
            side = enemySide;
        }
    }
    if (side < 0) return false;

    const Stats stats = player.getStats();
    for (Enemy& enemy : enemies.enemies) {
        if (!enemy.active || !CheckCollisionCircleRec(enemy.position, enemy.radius, areas[side])) continue;

        enemy.knockback = ((side == 1) ? -MELEE_KNOCKBACK : MELEE_KNOCKBACK) * enemy.stagger;
        DamageEnemy(combat, player, enemy, stats.attackDamage);
    }

    PlaySfx(Sfx::SWORD);
    player.PlayAction(PlayerAnimState::ATTACK1, side == 1, std::min(MELEE_ANIM_TIME, player.AttackInterval()));
    return true;
}

void CombatUpdate(Combat& combat, EnemyPool& enemies, Player& player, const World& world, bool canAttack, float dt)
{
    const Stats stats = player.getStats();
    Rectangle hitbox = player.getHitbox();
    Vector2 center = { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };

    // Bastion: the knight's aura hits every enemy it touches, even while he casts
    if (player.getCharacter().passive == Passive::BASTION) {
        combat.auraTimer -= dt;
        if (combat.auraTimer <= 0.0f) {
            combat.auraTimer += KNIGHT_AURA_TICK;
            const float radius = AuraRadius(stats);
            const float damage = AuraDamage(stats);
            int inside = 0;
            const float thorns = player.hasThorns() ? THORNS_DAMAGE * EffectiveHealth(stats) : 0.0f; // the Taunt's, on whoever touches him
            for (Enemy& enemy : enemies.enemies) {
                if (!enemy.active) continue;
                bool inAura = CheckCollisionCircles(center, radius, enemy.position, enemy.radius);
                bool pricked = thorns > 0.0f && enemy.touching;
                if (!inAura && !pricked) continue;
                inside += inAura;
                DamageEnemy(combat, player, enemy, (inAura ? damage : 0.0f) + (pricked ? thorns : 0.0f));
            }
            // The crowd it holds keeps the knight standing
            player.HealShown(std::min(inside, KNIGHT_AURA_HEAL_ENEMIES) * KNIGHT_AURA_HEAL * stats.maxHealth * KNIGHT_AURA_TICK, HealSource::AURA);
        }
    }

    combat.attackTimer -= dt;
    if (!canAttack) combat.attackTimer = std::max(combat.attackTimer, 0.0f);

    if (canAttack && combat.attackTimer <= 0.0f) {
        // Keep the remainder while firing, stay ready when there is no target
        bool attacked = player.getAttackClass() == AttackClass::MELEE
            ? SwingAtNearest(combat, enemies, player, center)
            : FireAtNearest(combat, enemies, player, center);

        if (attacked) combat.attackTimer += player.AttackInterval();
        else combat.attackTimer = 0.0f;
    }

    for (Projectile& projectile : combat.projectiles) {
        if (!projectile.active) continue;

        projectile.position = Vector2Add(projectile.position, Vector2Scale(projectile.velocity, dt));
        projectile.life -= dt;
        if (projectile.life <= 0.0f) projectile.active = false;

        for (Enemy& enemy : enemies.enemies) {
            if (!projectile.active) break;
            if (!enemy.active || !CheckCollisionCircles(projectile.position, PROJECTILE_RADIUS, enemy.position, enemy.radius)) continue;

            projectile.active = false;
            bool crit = DamageEnemy(combat, player, enemy, stats.attackDamage);
            Passive passive = player.getCharacter().passive;
            if (crit && passive == Passive::EXPLOSIVE_ARROWS) {
                ExplodeArrow(combat, enemies, player, enemy);
                player.RefundCooldowns(ARCHER_CRIT_COOLDOWN);
            }
            if (passive == Passive::ARCANE_MASTERY) player.RestoreMana(ARCANE_MASTERY_MANA);
        }
    }

    // Rampart: spores sent back by the barrier hurt the first enemy they meet
    for (EnemyShot& shot : enemies.shots) {
        if (!shot.active || !shot.reflected) continue;
        for (Enemy& enemy : enemies.enemies) {
            if (!enemy.active || !CheckCollisionCircles(shot.position, ENEMY_SHOT_RADIUS, enemy.position, enemy.radius)) continue;
            DamageEnemy(combat, player, enemy, EffectiveHealth(stats) * RAMPART_REFLECT);
            shot.active = false;
            break;
        }
    }

    for (Popup& popup : combat.popups) {
        if (!popup.active) continue;

        popup.age += dt;
        popup.position.y -= POPUP_RISE_SPEED * dt;
        if (popup.age >= POPUP_LIFETIME) popup.active = false;
    }

    for (Burst& burst : combat.bursts) {
        burst.age += dt;
        if (burst.age >= EXPLOSION_TIME) burst.active = false;
    }

    for (Gem& gem : combat.gems) {
        if (!gem.active) continue;

        gem.position.y = std::min(gem.position.y + GEM_FALL_SPEED * dt, world.ground.y - GEM_RADIUS);

        if (Vector2Distance(gem.position, center) <= stats.pickupRadius) {
            gem.active = false;
            player.AddXp((float)gem.xp);
            PlaySfx(Sfx::PICKUP);
        }
    }

    for (Chest& chest : combat.chests) {
        if (!chest.active) continue;

        chest.position.y = std::min(chest.position.y + GEM_FALL_SPEED * dt, world.ground.y - CHEST_SIZE * 0.4f);

        if (Vector2Distance(chest.position, center) <= stats.pickupRadius) {
            chest.active = false;
            combat.chestsFound++;
        }
    }

    combat.flash = std::max(0.0f, combat.flash - dt);
}

static const Color CRIT_COLOR = { 255, 110, 30, 255 };

void CombatDraw(const Combat& combat, Texture2D arrow)
{
    for (const Gem& gem : combat.gems) {
        if (!gem.active) continue;
        // Elite and boss loot: a bigger golden crystal
        bool big = gem.xp >= ELITE_XP;
        float radius = big ? GEM_RADIUS * 1.8f : GEM_RADIUS;
        DrawPoly(gem.position, 4, radius, 0.0f, big ? ORANGE : DARKBLUE);
        DrawPoly(gem.position, 4, radius * 0.7f, 0.0f, big ? GOLD : SKYBLUE);
    }

    // Over the crystals, which pile up at the same spot
    for (const Chest& chest : combat.chests) {
        if (!chest.active) continue;
        // A wooden box with a golden band and lock, centered on its position
        const float w = CHEST_SIZE, h = CHEST_SIZE * 0.8f;
        const Rectangle body = { chest.position.x - w / 2.0f, chest.position.y - h / 2.0f, w, h };
        DrawCircleV(chest.position, w, Fade(GOLD, 0.2f)); // a glow: it must stand out on the dark ground
        DrawRectangleRec(body, BROWN);
        DrawRectangleRec({ body.x, body.y, w, h * 0.35f }, DARKBROWN);
        DrawRectangleRec({ body.x, body.y + h * 0.35f, w, h * 0.12f }, GOLD);
        DrawRectangleRec({ chest.position.x - w * 0.1f, body.y + h * 0.28f, w * 0.2f, h * 0.3f }, YELLOW);
        DrawRectangleLinesEx(body, 2.0f, BLACK);
    }

    for (const Projectile& projectile : combat.projectiles) {
        if (!projectile.active) continue;
        if (projectile.arrow) {
            // Rotated around its tip, which is the point that hits
            float angle = atan2f(projectile.velocity.y, projectile.velocity.x) * RAD2DEG;
            Rectangle src = { 0.0f, 0.0f, (float)arrow.width, (float)arrow.height };
            Rectangle dest = { projectile.position.x, projectile.position.y, arrow.width * ARROW_SCALE, arrow.height * ARROW_SCALE };
            DrawTexturePro(arrow, src, dest, { dest.width, dest.height / 2.0f }, angle, WHITE);
            continue;
        }
        // The wizard's orb: an arcane bolt, its head on the point that hits
        const float ORB_VFX_SCALE = 1.6f;
        Vector2 direction = Vector2Normalize(projectile.velocity);
        Vector2 body = Vector2Subtract(projectile.position, Vector2Scale(direction, VfxSize(Vfx::ARCANE_BOLT).x * ORB_VFX_SCALE * 0.35f));
        VfxDraw(Vfx::ARCANE_BOLT, body, PROJECTILE_LIFETIME - projectile.life, ORB_VFX_SCALE, atan2f(direction.y, direction.x) * RAD2DEG, false, WHITE, true);
    }

    for (const Burst& burst : combat.bursts) {
        if (!burst.active) continue;

        // The whole explosion plays within its time, about as wide as the blast
        float progress = burst.age / EXPLOSION_TIME;
        float scale = 2.0f * EXPLOSIVE_ARROW_RADIUS / VfxSize(Vfx::EXPLOSION).x;
        VfxDraw(Vfx::EXPLOSION, burst.position, progress * VfxLength(Vfx::EXPLOSION), scale, 0.0f, false, WHITE, false);
    }
    for (const Popup& popup : combat.popups) {
        if (!popup.active) continue;

        // Only critical hits have a color: merged hits and kills just grow
        const char* text = popup.crit ? TextFormat("%.0f!", popup.amount) : TextFormat("%.0f", popup.amount);
        int bonus = (popup.killed ? 1 : 0) + (popup.crit ? 2 : 0);
        int fontSize = std::min(POPUP_FONT_MAX, POPUP_FONT_MIN + POPUP_FONT_STEP * (popup.hits - 1 + bonus));
        Color color = popup.crit ? CRIT_COLOR : WHITE;
        float alpha = 1.0f - popup.age / POPUP_LIFETIME;
        int x = (int)popup.position.x - MeasureText(text, fontSize) / 2;
        int y = (int)popup.position.y - fontSize;

        DrawText(text, x + 2, y + 2, fontSize, Fade(BLACK, alpha));
        DrawText(text, x, y, fontSize, Fade(color, alpha));
    }
}
