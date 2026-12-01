#include "../include/enemy.hpp"
#include <algorithm>
#include "raymath.h"

// Sprite sheet layout: one row of flight frames
static const float ENEMY_FRAME_SIZE  = 32.0f;
static const int   ENEMY_FRAME_COUNT = 5;
static const float ENEMY_ANIM_FPS    = 12.0f;
static const float ENEMY_SCALE       = 2.0f;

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
    slot->health = ENEMY_HEALTH;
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

void EnemiesDraw(const EnemyPool& pool, Texture2D texture, float targetX, float animTime)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        const Enemy& enemy = pool.enemies[i];
        if (!enemy.active) continue;

        // The sheet faces left, a negative width flips it. The index shifts the flaps between enemies.
        int frame = ((int)(animTime * ENEMY_ANIM_FPS) + i) % ENEMY_FRAME_COUNT;
        Rectangle src = { frame * ENEMY_FRAME_SIZE, 0.0f, ENEMY_FRAME_SIZE, ENEMY_FRAME_SIZE };
        if (targetX > enemy.position.x) src.width = -src.width;

        float size = ENEMY_FRAME_SIZE * ENEMY_SCALE;
        Rectangle dest = { enemy.position.x - size / 2.0f, enemy.position.y - size / 2.0f, size, size };

        DrawTexturePro(texture, src, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
    }
}
