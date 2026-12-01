#include "../include/enemy.hpp"
#include <algorithm>
#include "raymath.h"

// Spawns off screen: left, right or above
static void SpawnEnemy(EnemyPool& pool, float cameraX, float maxY)
{
    Enemy* slot = std::find_if(std::begin(pool.enemies), std::end(pool.enemies), [](const Enemy& e) { return !e.active; });
    if (slot == std::end(pool.enemies)) return;

    float halfWidth = GetScreenWidth() / 2.0f;
    int side = GetRandomValue(0, 2);

    if (side == 2) {
        slot->position = { cameraX + GetRandomValue((int)-halfWidth, (int)halfWidth), -SPAWN_MARGIN };
    } else {
        float direction = (side == 0) ? -1.0f : 1.0f;
        slot->position = { cameraX + direction * (halfWidth + SPAWN_MARGIN), (float)GetRandomValue(0, (int)maxY) };
    }

    slot->aimOffset = {
        (float)GetRandomValue(-ENEMY_AIM_SPREAD, ENEMY_AIM_SPREAD),
        (float)GetRandomValue(-ENEMY_AIM_SPREAD, ENEMY_AIM_SPREAD)
    };
    slot->speed = ENEMY_SPEED * (1.0f + ENEMY_SPEED_VARIATION * GetRandomValue(-100, 100) / 100.0f);
    slot->active = true;
}

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt)
{
    Rectangle hitbox = player.getHitbox();
    Vector2 center = { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };
    float maxY = world.ground.y - ENEMY_RADIUS;

    pool.spawnTimer -= dt;
    if (pool.spawnTimer <= 0.0f) {
        pool.spawnTimer += std::max(SPAWN_INTERVAL_MIN, SPAWN_INTERVAL_START - runTime * SPAWN_INTERVAL_DECAY);

        int batch = std::min(MAX_ENEMIES, 1 + (int)(runTime / SPAWN_BATCH_PERIOD));
        for (int i = 0; i < batch; i++) SpawnEnemy(pool, center.x, maxY);
    }

    for (Enemy& enemy : pool.enemies) {
        if (!enemy.active) continue;

        enemy.position = Vector2MoveTowards(enemy.position, Vector2Add(center, enemy.aimOffset), enemy.speed * dt);
        enemy.position.y = std::min(enemy.position.y, maxY);

        if (Vector2Distance(enemy.position, center) > ENEMY_DESPAWN_DISTANCE) {
            enemy.active = false;
            continue;
        }

        if (CheckCollisionCircleRec(enemy.position, ENEMY_RADIUS, hitbox)) player.TakeDamage(ENEMY_DAMAGE);
    }
}

void EnemiesDraw(const EnemyPool& pool)
{
    for (const Enemy& enemy : pool.enemies) {
        if (!enemy.active) continue;

        DrawCircleV(enemy.position, ENEMY_RADIUS, DARKPURPLE);
        DrawCircleV(enemy.position, ENEMY_RADIUS * 0.8f, PURPLE);
        DrawCircleV({ enemy.position.x - 7.0f, enemy.position.y - 4.0f }, 4.0f, YELLOW);
        DrawCircleV({ enemy.position.x + 7.0f, enemy.position.y - 4.0f }, 4.0f, YELLOW);
    }
}
