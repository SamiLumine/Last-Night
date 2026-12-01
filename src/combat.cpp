#include "../include/combat.hpp"
#include <algorithm>
#include <iterator>
#include "raymath.h"

// Returns false when there was nothing to shoot at
static bool FireAtNearest(Combat& combat, const EnemyPool& enemies, Vector2 origin)
{
    const Enemy* target = nullptr;
    float best = ATTACK_RANGE;

    for (const Enemy& enemy : enemies.enemies) {
        float distance = Vector2Distance(origin, enemy.position);
        if (enemy.active && distance <= best) {
            best = distance;
            target = &enemy;
        }
    }
    if (!target) return false;

    Projectile* slot = std::find_if(std::begin(combat.projectiles), std::end(combat.projectiles), [](const Projectile& p) { return !p.active; });
    if (slot == std::end(combat.projectiles)) return false;

    // An enemy exactly on the player has no direction: any one hits it
    Vector2 direction = Vector2Normalize(Vector2Subtract(target->position, origin));
    if (Vector2LengthSqr(direction) == 0.0f) direction = { 1.0f, 0.0f };

    *slot = { origin, Vector2Scale(direction, PROJECTILE_SPEED), PROJECTILE_LIFETIME, true };
    return true;
}

static void DropGem(Combat& combat, Vector2 position)
{
    Gem* nearest = nullptr;

    for (Gem& gem : combat.gems) {
        if (!gem.active) {
            gem = { position, ENEMY_XP, true };
            return;
        }
        if (!nearest || Vector2Distance(gem.position, position) < Vector2Distance(nearest->position, position)) nearest = &gem;
    }

    // Pool full: no XP is lost, the nearest gem absorbs it
    nearest->xp += ENEMY_XP;
}

void CombatUpdate(Combat& combat, EnemyPool& enemies, Player& player, const World& world, float dt)
{
    const Stats stats = player.getStats();
    Rectangle hitbox = player.getHitbox();
    Vector2 center = { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };

    combat.attackTimer -= dt;
    if (combat.attackTimer <= 0.0f) {
        // Keep the remainder while firing, stay ready when there is no target
        if (FireAtNearest(combat, enemies, center)) combat.attackTimer += stats.attackInterval;
        else combat.attackTimer = 0.0f;
    }

    for (Projectile& projectile : combat.projectiles) {
        if (!projectile.active) continue;

        projectile.position = Vector2Add(projectile.position, Vector2Scale(projectile.velocity, dt));
        projectile.life -= dt;
        if (projectile.life <= 0.0f) projectile.active = false;

        for (Enemy& enemy : enemies.enemies) {
            if (!projectile.active) break;
            if (!enemy.active || !CheckCollisionCircles(projectile.position, PROJECTILE_RADIUS, enemy.position, ENEMY_RADIUS)) continue;

            projectile.active = false;
            enemy.health -= stats.attackDamage;

            if (enemy.health <= 0.0f) {
                enemy.active = false;
                DropGem(combat, enemy.position);
            }
        }
    }

    for (Gem& gem : combat.gems) {
        if (!gem.active) continue;

        gem.position.y = std::min(gem.position.y + GEM_FALL_SPEED * dt, world.ground.y - GEM_RADIUS);

        if (Vector2Distance(gem.position, center) <= stats.pickupRadius) {
            gem.active = false;
            player.AddXp(gem.xp);
        }
    }
}

void CombatDraw(const Combat& combat)
{
    for (const Gem& gem : combat.gems) {
        if (!gem.active) continue;
        DrawPoly(gem.position, 4, GEM_RADIUS, 0.0f, DARKBLUE);
        DrawPoly(gem.position, 4, GEM_RADIUS * 0.7f, 0.0f, SKYBLUE);
    }

    for (const Projectile& projectile : combat.projectiles) {
        if (!projectile.active) continue;
        DrawCircleV(projectile.position, PROJECTILE_RADIUS, ORANGE);
        DrawCircleV(projectile.position, PROJECTILE_RADIUS * 0.5f, YELLOW);
    }
}
