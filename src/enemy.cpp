#include "../include/enemy.hpp"
#include <algorithm>
#include <cmath>
#include "raymath.h"

static const float DEATH_FALL_SPEED = 400.0f; // pixels per second, a dead flyer drops to the ground
static const float DEATH_FADE_TIME  = 0.2f;   // last seconds of the death, the body fades out

// The monster sheets have 150 px frames with the body in the middle: the pivot puts the feet of walkers at the bottom of their circle.
// Animations: move, idle, attack, hit, death. The mushroom throws at the 6th frame of its attack: 6 / 12 fps = SHOOTER_WINDUP.
const EnemyType ENEMY_TYPES[ENEMY_TYPE_COUNT] = {
    { "Bat", "assets/sprite-sheets/bat.png", 32.0f,
      { { 0, 5, 12.0f }, { 0, 5, 12.0f }, { 0, 5, 12.0f }, { 0, 5, 12.0f }, { 0, 5, 12.0f } }, 2.0f, { 16.0f, 16.0f }, true, Movement::FLY,
      BAT_RADIUS, BAT_HEALTH, BAT_DAMAGE, BAT_SPEED, BAT_XP, BAT_UNLOCK, BAT_WEIGHT },
    { "Flying Eye", "assets/sprite-sheets/flying-eye.png", 150.0f,
      { { 0, 8, 14.0f }, { 0, 8, 14.0f }, { 1, 8, 14.0f }, { 2, 4, 16.0f }, { 3, 4, 8.0f } }, 1.8f, { 76.0f, 76.0f }, false, Movement::FLY,
      EYE_RADIUS, EYE_HEALTH, EYE_DAMAGE, EYE_SPEED, EYE_XP, EYE_UNLOCK, EYE_WEIGHT },
    { "Skeleton", "assets/sprite-sheets/skeleton.png", 150.0f,
      { { 0, 4, 6.0f }, { 1, 4, 6.0f }, { 2, 8, 12.0f }, { 3, 4, 16.0f }, { 4, 4, 8.0f } }, 2.2f, { 75.0f, 86.0f }, false, Movement::WALK,
      SKELETON_RADIUS, SKELETON_HEALTH, SKELETON_DAMAGE, SKELETON_SPEED, SKELETON_XP, SKELETON_UNLOCK, SKELETON_WEIGHT },
    { "Mushroom", "assets/sprite-sheets/mushroom.png", 150.0f,
      { { 0, 8, 10.0f }, { 1, 4, 6.0f }, { 2, 8, 12.0f }, { 3, 4, 16.0f }, { 4, 4, 8.0f } }, 2.2f, { 75.0f, 89.0f }, false, Movement::SHOOT,
      MUSHROOM_RADIUS, MUSHROOM_HEALTH, MUSHROOM_DAMAGE, MUSHROOM_SPEED, MUSHROOM_XP, MUSHROOM_UNLOCK, MUSHROOM_WEIGHT },
};

static float Duration(const EnemyAnimation& animation) { return animation.frameCount / animation.fps; }

// Weighted draw among the types unlocked at this time of the run
static int PickType(float runTime)
{
    int total = 0;
    for (const EnemyType& type : ENEMY_TYPES) if (runTime >= type.unlock) total += type.weight;

    int roll = GetRandomValue(0, total - 1);
    for (int i = 0; i < ENEMY_TYPE_COUNT; i++) {
        if (runTime < ENEMY_TYPES[i].unlock) continue;
        roll -= ENEMY_TYPES[i].weight;
        if (roll < 0) return i;
    }
    return 0;
}

static float GroundY(const World& world, const Enemy& enemy) { return world.ground.y - enemy.radius; }

// Spawns off screen: flyers left, right or above, walkers left or right on the ground
static void SpawnEnemy(EnemyPool& pool, const World& world, float cameraX, float runTime)
{
    Enemy* slot = std::find_if(std::begin(pool.enemies), std::end(pool.enemies), [](const Enemy& e) { return !e.active; });
    if (slot == std::end(pool.enemies)) return;

    *slot = {};
    slot->type = PickType(runTime);
    const EnemyType& type = ENEMY_TYPES[slot->type];
    slot->radius = type.radius;

    float halfWidth = GetScreenWidth() / 2.0f;
    bool flies = type.movement == Movement::FLY;
    int side = GetRandomValue(0, flies ? 2 : 1);

    if (side == 2) {
        slot->position = { cameraX + GetRandomValue((int)-halfWidth, (int)halfWidth), -SPAWN_MARGIN };
    } else {
        float direction = (side == 0) ? -1.0f : 1.0f;
        float y = flies ? (float)GetRandomValue(0, (int)GroundY(world, *slot)) : GroundY(world, *slot);
        slot->position = { cameraX + direction * (halfWidth + SPAWN_MARGIN), y };
    }

    slot->aimOffset = {
        (float)GetRandomValue(-ENEMY_AIM_SPREAD, ENEMY_AIM_SPREAD),
        (float)GetRandomValue(-ENEMY_AIM_SPREAD, ENEMY_AIM_SPREAD)
    };
    slot->speed = type.speed * (1.0f + ENEMY_SPEED_VARIATION * GetRandomValue(-100, 100) / 100.0f);
    slot->health = type.health * exp2f(runTime / ENEMY_HEALTH_DOUBLING) * (1.0f + ENEMY_HEALTH_VARIATION * GetRandomValue(-100, 100) / 100.0f);
    slot->armor = std::min(ENEMY_ARMOR_MAX, ENEMY_ARMOR_PER_MINUTE * runTime / 60.0f);
    slot->reduction = ENEMY_REDUCTION_MAX * (1.0f - exp2f(-std::max(0.0f, runTime - ENEMY_REDUCTION_START) / ENEMY_REDUCTION_HALF_TIME));
    slot->reload = SHOOTER_RELOAD;
    slot->moving = true;
    slot->active = true;
}

static void Shoot(EnemyPool& pool, Vector2 from, Vector2 to, float damage)
{
    EnemyShot* slot = std::find_if(std::begin(pool.shots), std::end(pool.shots), [](const EnemyShot& s) { return !s.active; });
    if (slot == std::end(pool.shots)) return;

    Vector2 direction = Vector2Normalize(Vector2Subtract(to, from));
    if (Vector2LengthSqr(direction) == 0.0f) direction = { 1.0f, 0.0f };
    *slot = { from, Vector2Scale(direction, ENEMY_SHOT_SPEED), damage, ENEMY_SHOT_LIFETIME, true };
}

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt)
{
    Rectangle hitbox = player.getHitbox();
    Vector2 center = { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };
    float damageScale = exp2f(runTime / ENEMY_DAMAGE_DOUBLING);

    pool.spawnTimer -= dt;
    if (pool.spawnTimer <= 0.0f) {
        pool.spawnTimer += 1.0f / (SPAWN_RATE_START + SPAWN_RATE_GROWTH * runTime + SPAWN_RATE_ACCEL * runTime * runTime);
        SpawnEnemy(pool, world, center.x, runTime);
    }

    for (Enemy& enemy : pool.enemies) {
        const EnemyType& type = ENEMY_TYPES[enemy.type];

        if (!enemy.active) {
            if (enemy.dying <= 0.0f) continue;
            // The body keeps its push and a flyer drops, nothing else
            enemy.dying -= dt;
            enemy.flash = std::max(0.0f, enemy.flash - dt);
            enemy.position.x += enemy.knockback * dt;
            enemy.knockback *= std::max(0.0f, 1.0f - KNOCKBACK_DAMPING * dt);
            enemy.position.y = std::min(enemy.position.y + DEATH_FALL_SPEED * dt, GroundY(world, enemy));
            continue;
        }

        float speed = enemy.speed * (enemy.slow > 0.0f ? ENEMY_SLOW_FACTOR : 1.0f);
        Vector2 aim = Vector2Add(center, enemy.aimOffset);

        if (type.movement == Movement::FLY) {
            enemy.position = Vector2MoveTowards(enemy.position, aim, speed * dt);
        }
        else {
            float target = aim.x;
            if (type.movement == Movement::SHOOT) {
                // Stays between its two distances, on the side where it is
                float gap = enemy.position.x - center.x;
                float side = gap < 0.0f ? -1.0f : 1.0f;
                float distance = fabsf(gap);
                if (distance < SHOOTER_RANGE_MIN) target = center.x + side * SHOOTER_RANGE_MAX;
                else if (distance > SHOOTER_RANGE_MAX) target = center.x + side * SHOOTER_RANGE_MIN;
                else target = enemy.position.x;

                // Throw: stands still, the spore leaves at SHOOTER_WINDUP toward where the player is then
                const float throwTime = Duration(type.animations[(int)EnemyAnim::ATTACK]);
                enemy.reload -= dt;
                if (enemy.reload <= 0.0f && Vector2Distance(enemy.position, center) <= SHOOTER_FIRE_RANGE) {
                    enemy.attack = throwTime;
                    enemy.loaded = true;
                    enemy.reload = SHOOTER_RELOAD;
                }
                if (enemy.attack > 0.0f) {
                    enemy.attack -= dt;
                    target = enemy.position.x;
                    if (enemy.loaded && throwTime - enemy.attack >= SHOOTER_WINDUP) {
                        Shoot(pool, enemy.position, center, type.damage * damageScale);
                        enemy.loaded = false;
                    }
                }
            }
            float before = enemy.position.x;
            enemy.position.x = before + Clamp(target - before, -speed * dt, speed * dt);
            enemy.moving = enemy.position.x != before;
        }

        enemy.flash = std::max(0.0f, enemy.flash - dt);
        enemy.hurt = std::max(0.0f, enemy.hurt - dt);
        enemy.slow = std::max(0.0f, enemy.slow - dt);
        enemy.position.x += enemy.knockback * dt;
        enemy.knockback *= std::max(0.0f, 1.0f - KNOCKBACK_DAMPING * dt);
        enemy.position.y = type.movement == Movement::FLY ? std::min(enemy.position.y, GroundY(world, enemy)) : GroundY(world, enemy);

        if (Vector2Distance(enemy.position, center) > ENEMY_DESPAWN_DISTANCE) {
            enemy.active = false;
            continue;
        }

        enemy.touching = CheckCollisionCircleRec(enemy.position, enemy.radius, hitbox);
        if (enemy.touching) player.TakeDamage(type.damage * damageScale);
    }

    for (EnemyShot& shot : pool.shots) {
        if (!shot.active) continue;

        shot.position = Vector2Add(shot.position, Vector2Scale(shot.velocity, dt));
        shot.life -= dt;
        if (shot.life <= 0.0f || shot.position.y > world.ground.y) shot.active = false;
        else if (CheckCollisionCircleRec(shot.position, ENEMY_SHOT_RADIUS, hitbox)) {
            player.TakeDamage(shot.damage);
            shot.active = false;
        }
    }
}

static const Color SLOW_TINT  = { 140, 200, 255, 255 };
static const Color SPORE_DARK = { 110, 20, 40, 255 };
static const Color SPORE      = { 220, 70, 90, 255 };

void EnemiesDraw(const EnemyPool& pool, const Texture2D textures[ENEMY_TYPE_COUNT], float targetX, float animTime)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        const Enemy& enemy = pool.enemies[i];
        if (!enemy.active && enemy.dying <= 0.0f) continue;

        const EnemyType& type = ENEMY_TYPES[enemy.type];

        // One-shot animations play from their start and hold their last frame; the others loop
        EnemyAnim anim = enemy.moving ? EnemyAnim::MOVE : EnemyAnim::IDLE;
        float elapsed = animTime;
        bool loop = true;
        if (!enemy.active)          { anim = EnemyAnim::DEATH;  elapsed = ENEMY_DEATH_TIME - enemy.dying; loop = false; }
        else if (enemy.attack > 0.0f) { anim = EnemyAnim::ATTACK; elapsed = Duration(type.animations[(int)anim]) - enemy.attack; loop = false; }
        else if (enemy.hurt > 0.0f) { anim = EnemyAnim::HIT;    elapsed = ENEMY_HURT_TIME - enemy.hurt; loop = false; }
        else if (enemy.touching)    { anim = EnemyAnim::ATTACK; }

        const EnemyAnimation& animation = type.animations[(int)anim];
        int frame = (int)(elapsed * animation.fps);
        frame = loop ? (frame + i) % animation.frameCount : std::min(frame, animation.frameCount - 1); // the index shifts loops between enemies
        Rectangle src = { frame * type.frameSize, animation.row * type.frameSize, type.frameSize, type.frameSize };
        bool faceRight = targetX > enemy.position.x;
        if (faceRight == type.facesLeft) src.width = -src.width; // a negative width flips the frame

        float size = type.frameSize * type.scale;
        float pivotX = src.width < 0.0f ? type.frameSize - type.pivot.x : type.pivot.x;
        Rectangle dest = { enemy.position.x - pivotX * type.scale, enemy.position.y - type.pivot.y * type.scale, size, size };

        Color tint = enemy.flash > 0.0f ? RED : enemy.slow > 0.0f && enemy.active ? SLOW_TINT : WHITE;
        if (!enemy.active) tint = Fade(tint, std::min(1.0f, enemy.dying / DEATH_FADE_TIME));
        DrawTexturePro(textures[enemy.type], src, dest, { 0.0f, 0.0f }, 0.0f, tint);
    }

    for (const EnemyShot& shot : pool.shots) {
        if (!shot.active) continue;
        DrawCircleV(shot.position, ENEMY_SHOT_RADIUS, SPORE_DARK);
        DrawCircleV(shot.position, ENEMY_SHOT_RADIUS * 0.6f, SPORE);
    }
}
