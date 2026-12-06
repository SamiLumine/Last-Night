#include "../include/enemy.hpp"
#include "../include/vfx.hpp"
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
    { "Goblin Warlord", "assets/sprite-sheets/goblin.png", 150.0f,
      { { 0, 8, 10.0f }, { 1, 4, 6.0f }, { 2, 8, 12.0f }, { 3, 4, 16.0f }, { 4, 4, 8.0f } }, 5.0f, { 75.0f, 87.0f }, false, Movement::CHARGE,
      BOSS_RADIUS, BOSS_HEALTH, BOSS_DAMAGE, BOSS_SPEED, BOSS_XP, BOSS_FIRST, 0 },
    { "Evil Wizard", "assets/sprite-sheets/evil-wizard.png", 150.0f,
      { { 0, 8, 10.0f }, { 1, 8, 8.0f }, { 2, 8, 12.0f }, { 3, 4, 16.0f }, { 4, 5, 8.0f } }, 2.0f, { 72.0f, 86.0f }, false, Movement::SUMMON,
      SUMMONER_RADIUS, SUMMONER_HEALTH, SUMMONER_DAMAGE, SUMMONER_SPEED, SUMMONER_XP, SUMMONER_UNLOCK, SUMMONER_WEIGHT },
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

// Spawns off screen: flyers left, right or above, walkers left or right on the ground. Returns nullptr when the pool is full.
static Enemy* SpawnEnemy(EnemyPool& pool, const World& world, float cameraX, float runTime, int typeIndex, Rank rank)
{
    Enemy* slot = std::find_if(std::begin(pool.enemies), std::end(pool.enemies), [](const Enemy& e) { return !e.active; });
    if (slot == std::end(pool.enemies)) return nullptr;

    *slot = {};
    slot->type = typeIndex;
    slot->rank = rank;
    const EnemyType& type = ENEMY_TYPES[typeIndex];
    bool elite = rank == Rank::ELITE;
    slot->size = elite ? ELITE_SIZE : 1.0f;
    slot->radius = type.radius * slot->size;
    slot->stagger = rank == Rank::BOSS ? BOSS_STAGGER : elite ? ELITE_STAGGER : 1.0f;
    slot->xp = elite ? ELITE_XP : type.xp;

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
    if (elite) slot->health *= ELITE_HEALTH;
    slot->maxHealth = slot->health;
    slot->armor = std::min(ENEMY_ARMOR_MAX, ENEMY_ARMOR_PER_MINUTE * runTime / 60.0f);
    slot->reduction = ENEMY_REDUCTION_MAX * (1.0f - exp2f(-std::max(0.0f, runTime - ENEMY_REDUCTION_START) / ENEMY_REDUCTION_HALF_TIME));
    slot->reload = type.movement == Movement::CHARGE ? BOSS_CHARGE_RELOAD / 2.0f : type.movement == Movement::SUMMON ? SUMMON_RELOAD / 2.0f : SHOOTER_RELOAD;
    slot->moving = true;
    slot->active = true;
    return slot;
}

static bool BossAlive(const EnemyPool& pool)
{
    return std::any_of(std::begin(pool.enemies), std::end(pool.enemies), [](const Enemy& e) { return e.active && e.rank == Rank::BOSS; });
}

// Ground enemies push each other apart along the ground, the bigger one moves less. Flyers pass through everything.
static void SeparateGroundEnemies(EnemyPool& pool)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        Enemy& a = pool.enemies[i];
        if (!a.active || ENEMY_TYPES[a.type].movement == Movement::FLY) continue;
        for (int j = i + 1; j < MAX_ENEMIES; j++) {
            Enemy& b = pool.enemies[j];
            if (!b.active || ENEMY_TYPES[b.type].movement == Movement::FLY) continue;
            float gap = b.position.x - a.position.x;
            float overlap = ENEMY_GROUND_SPACING * (a.radius + b.radius) - fabsf(gap);
            if (overlap <= 0.0f) continue;
            float side = gap < 0.0f ? -1.0f : 1.0f; // same spot: the lower index goes left
            float total = a.radius + b.radius;
            a.position.x -= side * overlap * b.radius / total;
            b.position.x += side * overlap * a.radius / total;
        }
    }
}

static void Shoot(EnemyPool& pool, Vector2 from, Vector2 to, float damage)
{
    EnemyShot* slot = std::find_if(std::begin(pool.shots), std::end(pool.shots), [](const EnemyShot& s) { return !s.active; });
    if (slot == std::end(pool.shots)) return;

    Vector2 direction = Vector2Normalize(Vector2Subtract(to, from));
    if (Vector2LengthSqr(direction) == 0.0f) direction = { 1.0f, 0.0f };
    *slot = { from, Vector2Scale(direction, ENEMY_SHOT_SPEED), damage, ENEMY_SHOT_LIFETIME, false, true };
}

// The bats appear around and above the caster, already on screen
static void Summon(EnemyPool& pool, const World& world, Vector2 at, float runTime)
{
    for (int i = 0; i < SUMMON_COUNT; i++) {
        Enemy* bat = SpawnEnemy(pool, world, at.x, runTime, BAT_TYPE, Rank::NORMAL);
        if (bat == nullptr) return; // pool full
        bat->position = { at.x + GetRandomValue((int)-SUMMON_SPREAD, (int)SUMMON_SPREAD), at.y - GetRandomValue(0, (int)SUMMON_SPREAD) };
        bat->xp = 0; // no farming: only the summoner rewards
    }
}

void EnemiesUpdate(EnemyPool& pool, Player& player, const World& world, float runTime, float dt)
{
    Rectangle hitbox = player.getHitbox();
    Vector2 center = { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };
    if (!player.isInvisible()) pool.lastSeen = center;
    const Vector2 seen = pool.lastSeen; // what the foes chase and shoot at
    float damageScale = exp2f(runTime / ENEMY_DAMAGE_DOUBLING);

    pool.spawnTimer -= dt;
    if (pool.spawnTimer <= 0.0f) {
        pool.spawnTimer += 1.0f / (SPAWN_RATE_START + SPAWN_RATE_GROWTH * runTime + SPAWN_RATE_ACCEL * runTime * runTime);
        SpawnEnemy(pool, world, center.x, runTime, PickType(runTime), Rank::NORMAL);
    }

    // Elites and bosses keep their date until a slot is free; a boss waits for the previous one to die
    if (runTime >= pool.nextElite && SpawnEnemy(pool, world, center.x, runTime, PickType(runTime), Rank::ELITE)) pool.nextElite += ELITE_INTERVAL;
    if (runTime >= pool.nextBoss && !BossAlive(pool) && SpawnEnemy(pool, world, center.x, runTime, BOSS_TYPE, Rank::BOSS)) {
        pool.nextBoss += BOSS_INTERVAL;
        pool.banner = BOSS_BANNER_TIME;
    }
    pool.banner = std::max(0.0f, pool.banner - dt);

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
        Vector2 aim = Vector2Add(seen, enemy.aimOffset);
        float damage = type.damage * damageScale * (enemy.rank == Rank::ELITE ? ELITE_DAMAGE : 1.0f) * (enemy.weaken > 0.0f ? TAUNT_WEAKEN_FACTOR : 1.0f);

        if (enemy.stun > 0.0f) {
            enemy.moving = false;
        }
        else if (type.movement == Movement::FLY) {
            enemy.position = Vector2MoveTowards(enemy.position, aim, speed * dt);
        }
        else {
            float target = aim.x;
            if (type.movement == Movement::SHOOT || type.movement == Movement::SUMMON) {
                const bool summons = type.movement == Movement::SUMMON;
                // Stays between its two distances, on the side where it is
                float gap = enemy.position.x - seen.x;
                float side = gap < 0.0f ? -1.0f : 1.0f;
                float distance = fabsf(gap);
                if (distance < SHOOTER_RANGE_MIN) target = seen.x + side * SHOOTER_RANGE_MAX;
                else if (distance > SHOOTER_RANGE_MAX) target = seen.x + side * SHOOTER_RANGE_MIN;
                else target = enemy.position.x;

                // Throw: stands still, the spore leaves (or the bats appear) after the windup, toward where the player is then
                const float throwTime = Duration(type.animations[(int)EnemyAnim::ATTACK]);
                const float windup = summons ? SUMMON_WINDUP : SHOOTER_WINDUP;
                enemy.reload -= dt;
                if (enemy.reload <= 0.0f && Vector2Distance(enemy.position, seen) <= SHOOTER_FIRE_RANGE) {
                    enemy.attack = enemy.attackLength = throwTime;
                    enemy.loaded = true;
                    enemy.reload = summons ? SUMMON_RELOAD : SHOOTER_RELOAD;
                }
                if (enemy.attack > 0.0f) {
                    enemy.attack -= dt;
                    target = enemy.position.x;
                    if (enemy.loaded && throwTime - enemy.attack >= windup) {
                        if (summons) Summon(pool, world, enemy.position, runTime);
                        else Shoot(pool, enemy.position, seen, damage);
                        enemy.loaded = false;
                    }
                }
            }
            else if (type.movement == Movement::CHARGE) {
                enemy.reload -= dt;
                if (enemy.attack <= 0.0f && enemy.reload <= 0.0f && fabsf(enemy.position.x - seen.x) <= BOSS_CHARGE_RANGE) {
                    enemy.attack = enemy.attackLength = BOSS_CHARGE_WINDUP + BOSS_CHARGE_TIME;
                    enemy.chargeDir = seen.x < enemy.position.x ? -1.0f : 1.0f;
                    enemy.reload = BOSS_CHARGE_RELOAD;
                }
                if (enemy.attack > 0.0f) {
                    enemy.attack -= dt;
                    target = enemy.position.x; // stands during the windup
                    if (enemy.attackLength - enemy.attack >= BOSS_CHARGE_WINDUP) {
                        target += enemy.chargeDir * BOSS_CHARGE_SPEED * dt; // the rush ignores the slow
                        speed = BOSS_CHARGE_SPEED;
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
        enemy.stun = std::max(0.0f, enemy.stun - dt);
        enemy.weaken = std::max(0.0f, enemy.weaken - dt);
        enemy.shred = std::max(0.0f, enemy.shred - dt);
        enemy.position.x += enemy.knockback * dt;
        enemy.knockback *= std::max(0.0f, 1.0f - KNOCKBACK_DAMPING * dt);
        enemy.position.y = type.movement == Movement::FLY ? std::min(enemy.position.y, GroundY(world, enemy)) : GroundY(world, enemy);

        if (enemy.rank == Rank::NORMAL && Vector2Distance(enemy.position, center) > ENEMY_DESPAWN_DISTANCE) {
            enemy.active = false;
            continue;
        }

        enemy.touching = enemy.stun <= 0.0f && CheckCollisionCircleRec(enemy.position, enemy.radius, hitbox);
        if (enemy.touching) player.TakeDamage(damage);
    }
    SeparateGroundEnemies(pool);

    for (EnemyShot& shot : pool.shots) {
        if (!shot.active) continue;

        shot.position = Vector2Add(shot.position, Vector2Scale(shot.velocity, dt));
        shot.life -= dt;
        if (shot.life <= 0.0f || shot.position.y > world.ground.y) shot.active = false;
        else if (!shot.reflected && CheckCollisionCircleRec(shot.position, ENEMY_SHOT_RADIUS, hitbox)) {
            if (player.hasBarrier() && player.getCharacter().passive == Passive::BASTION) { // Rampart sends it back where it came from
                shot.velocity = Vector2Negate(shot.velocity);
                shot.reflected = true;
            }
            else {
                player.TakeDamage(shot.damage);
                shot.active = false;
            }
        }
    }
}

static const Color SLOW_TINT  = { 140, 200, 255, 255 };
static const Color STUN_TINT  = { 255, 230, 120, 255 };
static const Color SHRED_TINT = { 255, 150, 110, 255 }; // armor torn by Arrow Rain
static const Color ELITE_TINT = { 255, 215, 120, 255 }; // golden
static const Color WINDUP_TINT = { 255, 150, 40, 255 }; // the boss flashes before its rush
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
        else if (enemy.attack > 0.0f) { anim = EnemyAnim::ATTACK; elapsed = enemy.attackLength - enemy.attack; loop = false; }
        else if (enemy.hurt > 0.0f) { anim = EnemyAnim::HIT;    elapsed = ENEMY_HURT_TIME - enemy.hurt; loop = false; }
        else if (enemy.touching)    { anim = EnemyAnim::ATTACK; }

        // The rush of a charger runs at double speed after its windup
        bool windup = type.movement == Movement::CHARGE && enemy.active && enemy.attack > 0.0f && enemy.attackLength - enemy.attack < BOSS_CHARGE_WINDUP;
        if (type.movement == Movement::CHARGE && enemy.active && enemy.attack > 0.0f && !windup) { anim = EnemyAnim::MOVE; elapsed = animTime * 2.0f; loop = true; }

        const EnemyAnimation& animation = type.animations[(int)anim];
        int frame = (int)(elapsed * animation.fps);
        frame = loop ? (frame + i) % animation.frameCount : std::min(frame, animation.frameCount - 1); // the index shifts loops between enemies
        Rectangle src = { frame * type.frameSize, animation.row * type.frameSize, type.frameSize, type.frameSize };
        bool faceRight = targetX > enemy.position.x;
        if (faceRight == type.facesLeft) src.width = -src.width; // a negative width flips the frame

        float scale = type.scale * enemy.size;
        float size = type.frameSize * scale;
        float pivotX = src.width < 0.0f ? type.frameSize - type.pivot.x : type.pivot.x;
        Rectangle dest = { enemy.position.x - pivotX * scale, enemy.position.y - type.pivot.y * scale, size, size };

        Color normal = enemy.rank == Rank::ELITE ? ELITE_TINT : WHITE;
        if (windup && (int)(animTime * 12.0f) % 2 == 0) normal = WINDUP_TINT;
        Color tint = enemy.flash > 0.0f ? RED : !enemy.active ? normal : enemy.stun > 0.0f ? STUN_TINT : enemy.shred > 0.0f ? SHRED_TINT : enemy.slow > 0.0f ? SLOW_TINT : normal;
        if (!enemy.active) tint = Fade(tint, std::min(1.0f, enemy.dying / DEATH_FADE_TIME));
        DrawTexturePro(textures[enemy.type], src, dest, { 0.0f, 0.0f }, 0.0f, tint);
        if (enemy.active && enemy.stun > 0.0f) VfxDraw(Vfx::STUN_STARS, { enemy.position.x, enemy.position.y - enemy.radius - 14.0f }, animTime, 2.0f, 0.0f, false, WHITE, true);

        // Elites carry a small health bar; the boss has its own at the top of the screen
        if (enemy.active && enemy.rank == Rank::ELITE) {
            Rectangle bar = { enemy.position.x - enemy.radius, enemy.position.y - enemy.radius - 22.0f, enemy.radius * 2.0f, 6.0f };
            DrawRectangleRec(bar, Fade(BLACK, 0.7f));
            DrawRectangleRec({ bar.x, bar.y, bar.width * enemy.health / enemy.maxHealth, bar.height }, GOLD);
        }
    }

    for (const EnemyShot& shot : pool.shots) {
        if (!shot.active) continue;
        DrawCircleV(shot.position, ENEMY_SHOT_RADIUS, shot.reflected ? ORANGE : SPORE_DARK);
        DrawCircleV(shot.position, ENEMY_SHOT_RADIUS * 0.6f, shot.reflected ? GOLD : SPORE);
    }
}

void DrawBossHud(const EnemyPool& pool)
{
    const Enemy* boss = std::find_if(std::begin(pool.enemies), std::end(pool.enemies), [](const Enemy& e) { return e.active && e.rank == Rank::BOSS; });
    if (boss == std::end(pool.enemies)) return;

    const char* name = ENEMY_TYPES[boss->type].name;
    const float width = 500.0f;
    const Rectangle frame = { (GetScreenWidth() - width) / 2.0f, 80.0f, width, 18.0f };
    DrawRectangleRec(frame, Fade(BLACK, 0.6f));
    DrawRectangleRec({ frame.x, frame.y, frame.width * boss->health / boss->maxHealth, frame.height }, MAROON);
    DrawRectangleLinesEx(frame, 2.0f, GOLD);
    DrawText(name, (GetScreenWidth() - MeasureText(name, 20)) / 2, (int)(frame.y + frame.height) + 4, 20, GOLD);

    if (pool.banner > 0.0f) {
        float alpha = std::min(1.0f, pool.banner);
        DrawText(name, (GetScreenWidth() - MeasureText(name, 60)) / 2, 200, 60, Fade(GOLD, alpha));
    }
}
