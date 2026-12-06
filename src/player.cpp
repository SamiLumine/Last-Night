#include "../include/player.hpp"
#include "../include/audio.hpp"
#include "../include/config.hpp"
#include "../include/vfx.hpp"
#include <algorithm>
#include <cmath>

static void SetHitboxFromSheet(Player& player, const SpriteSheet& sheet)
{
    player.setHitboxShape(sheet.hitbox.x * sheet.scale, sheet.hitbox.y * sheet.scale, sheet.hitbox.width * sheet.scale, sheet.hitbox.height * sheet.scale);
}

Player::Player(const Character& c, Vector2 pos, Vector2 vel, Texture2D tex, Stats s) 
    : Entity(pos, vel, tex, s), xp(0.0f), currentFrame(0), frameTime(0.0f), character(c), state(PlayerState::IDLE), animState(PlayerAnimState::IDLE){
        SetHitboxFromSheet(*this, *c.sprite);
};

void Player::Reset(const Character& c, Texture2D tex, Vector2 pos) {
    character = c;
    setTexture(tex);
    SetHitboxFromSheet(*this, *c.sprite);
    setPosition(pos);
    setVelocity({0.0f, 0.0f});
    setStats(c.base);
    xp = 0.0f;
    actionTimer = 0.0f;
    hitTimer = 0.0f;
    dashTimer = 0.0f;
    sprintTimer = 0.0f;
    sprintCooldown = 0.0f;
    focusTimer = 0.0f;
    retributionTimer = 0.0f;
    retribution = 0;
    thornsTimer = 0.0f;
    invisibleTimer = 0.0f;
    glideTimer = 0.0f;
    bloodMoonTimer = 0.0f;
    counterTimer = 0.0f;
    counters = 0;
    cooldownRefund = 0.0f;
    level = 1;
    isGrounded = false;
    facingLeft = false;
    invulnTimer = 0.0f;
    shields = 0;
    whetstones = 0;
    shieldTimer = 0.0f;
    barrier = 0.0f;
    barrierTimer = 0.0f;
    shownHeal = 0.0f;
    tally = {};
    rage = 0;
    healAge = HEAL_NUMBER_TIME;
    state = PlayerState::IDLE;
    SetAnimState(PlayerAnimState::IDLE);
}

void Player::TakeDamage(float amount) {
    if (!isAlive() || invulnTimer > 0.0f) return;
    if (counterTimer > 0.0f) { // Counter Stance: parried, struck back by the abilities' update
        invulnTimer = getStats().invulnTime;
        counters++;
        tally.avoided++;
        return;
    }

    // A dodge also starts the invulnerability, or a lasting contact would hit on the next frame
    invulnTimer = getStats().invulnTime;

    if (shields > 0 && shieldTimer <= 0.0f) { // the shield takes the whole hit
        shieldTimer = SHIELD_COOLDOWN / shields;
        tally.avoided++;
        PlaySfx(Sfx::EXPLOSION);
        return;
    }

    Stats s = getStats();
    if (GetRandomValue(0, 999) < (int)(std::min(s.dodge, DodgeCap()) * 1000.0f)) { tally.avoided++; return; }
    if (retributionTimer > 0.0f) retribution = std::min(RETRIBUTION_MAX, retribution + 1); // a hit taken, even into the barrier

    float damage = amount * (1.0f - s.armor);
    float absorbed = std::min(barrier, damage);
    barrier -= absorbed;
    tally.absorbed += absorbed;
    tally.taken += std::min(s.currentHealth, damage - absorbed);
    s.currentHealth = std::max(0.0f, s.currentHealth - (damage - absorbed));
    setStats(s);
    if (isAlive()) hitTimer = PLAYER_HIT_TIME;
    PlaySfx(isAlive() ? Sfx::PLAYER_HIT : Sfx::PLAYER_DEATH);
}

float Player::Heal(float amount, HealSource source) {
    Stats s = getStats();
    float before = s.currentHealth;
    s.currentHealth = std::min(s.maxHealth, s.currentHealth + amount);
    setStats(s);
    tally.healed[(int)source] += s.currentHealth - before;
    return s.currentHealth - before;
}

void Player::HealShown(float amount, HealSource source) {
    if (!isAlive()) return; // a hit taken in the same frame can be lethal
    if (healAge >= HEAL_NUMBER_TIME) shownHeal = 0.0f;
    shownHeal += Heal(amount, source);
    if (shownHeal > 0.0f) healAge = 0.0f; // at full health nothing shows
}

void Player::OnHit(float dealt) {
    switch (character.passive) {
        case Passive::BLOODTHIRST:
            HealShown(dealt * LIFE_STEAL * (bloodMoonTimer > 0.0f ? BLOOD_MOON_STEAL : 1.0f), HealSource::LIFE_STEAL);
            break;
        case Passive::EXPLOSIVE_ARROWS:
        case Passive::ARCANE_MASTERY:
        case Passive::BASTION:
            break; // handled by the projectiles, the abilities and the combat update
    }
}

void Player::CountHit(float damage, float landed, bool kill) {
    tally.dealt += landed;
    tally.biggestHit = std::max(tally.biggestHit, damage);
    tally.kills += kill;
    if (kill && character.passive == Passive::BLOODTHIRST) rage = std::min(RAGE_MAX, rage + 1);
}

void Player::CountKill(bool elite, bool boss, bool summoner) {
    tally.elites += elite;
    tally.bosses += boss;
    tally.summoners += summoner;
    tally.flightKills += glideTimer > 0.0f;
}

void Player::PlayAction(PlayerAnimState anim, bool left, float duration) {
    facingLeft = left;
    actionTimer = duration;
    actionDuration = duration;
    actionAnim = anim;
    if (hitTimer > 0.0f) return; // the hit animation finishes first, the action's takes over after it
    animState = anim;
    currentFrame = 0;
    frameTime = 0.0f;
}

void Player::Dash(float speed, float duration) {
    dashSpeed = facingLeft ? -speed : speed;
    dashTimer = duration;
}

void Player::MakeInvulnerable(float duration) {
    invulnTimer = std::max(invulnTimer, duration);
}

void Player::RestoreMana(float amount) {
    Stats s = getStats();
    s.currentMana = std::min(s.maxMana, s.currentMana + amount);
    setStats(s);
}

void Player::SpendMana(float amount) {
    Stats s = getStats();
    s.currentMana = std::max(0.0f, s.currentMana - amount);
    setStats(s);
    tally.manaSpent += amount;
    if (character.passive == Passive::ARCANE_MASTERY) HealShown(amount * WIZARD_MANA_HEAL * s.maxHealth, HealSource::MANA);
}

int Player::XpForNextLevel() const {
    return XP_BASE + XP_GROWTH * (level - 1);
}

void Player::LevelUp(Stats upgraded) {
    xp -= XpForNextLevel();
    level++;

    const Growth& growth = character.growth;
    upgraded.maxHealth += growth.maxHealth;
    upgraded.currentHealth += growth.maxHealth;
    upgraded.armor = std::min(ARMOR_MAX, upgraded.armor + growth.armor);
    upgraded.attackDamage += growth.attackDamage;
    upgraded.critChance = std::min(upgraded.critChanceMax, upgraded.critChance + growth.critChance);
    upgraded.dodge = std::min(upgraded.dodgeMax, upgraded.dodge + growth.dodge);
    tally.healed[(int)HealSource::LEVEL] += std::max(0.0f, upgraded.currentHealth - getStats().currentHealth); // growth and Vitality
    setStats(upgraded);
}

void Player::Update(const World& world, float dt) {
    invulnTimer = std::max(0.0f, invulnTimer - dt);
    shieldTimer = std::max(0.0f, shieldTimer - dt);
    barrierTimer = std::max(0.0f, barrierTimer - dt);
    if (barrierTimer <= 0.0f) barrier = 0.0f;
    healAge += dt;
    actionTimer = std::max(0.0f, actionTimer - dt);
    hitTimer = std::max(0.0f, hitTimer - dt);
    dashTimer = std::max(0.0f, dashTimer - dt);
    sprintTimer = std::max(0.0f, sprintTimer - dt);
    sprintCooldown = std::max(0.0f, sprintCooldown - dt);
    focusTimer = std::max(0.0f, focusTimer - dt);
    retributionTimer = std::max(0.0f, retributionTimer - dt);
    thornsTimer = std::max(0.0f, thornsTimer - dt);
    invisibleTimer = std::max(0.0f, invisibleTimer - dt);
    glideTimer = std::max(0.0f, glideTimer - dt);
    bloodMoonTimer = std::max(0.0f, bloodMoonTimer - dt);
    counterTimer = std::max(0.0f, counterTimer - dt);

    if (IsKeyPressed(KEY_LEFT_SHIFT) && sprintCooldown <= 0.0f) {
        sprintTimer = SPRINT_TIME;
        sprintCooldown = SprintCooldownTotal();
    }

    if (character.canRegen && isAlive()) Heal(getStats().regen * dt, HealSource::REGEN); // a dead hero stays dead

    Stats s = getStats();
    s.currentMana = std::min(s.maxMana, s.currentMana + s.manaRegen * dt);
    setStats(s);

    UpdateState();
    UpdateAnimation(dt);
    UpdateMovement(world, dt);
}

float Player::AttackInterval() const {
    float focus = focusTimer > 0.0f ? 1.0f + FOCUS_ATTACK_SPEED : 1.0f;
    return std::max(ATTACK_INTERVAL_MIN, getStats().attackInterval / ((1.0f + RAGE_ATTACK_SPEED * rage) * focus));
}

float Player::SprintCooldownTotal() const {
    float gained = std::max(0.0f, getStats().speed - character.base.speed);
    return std::max(SPRINT_COOLDOWN_MIN, SPRINT_COOLDOWN - SPRINT_COOLDOWN_PER_SPEED * gained);
}

void Player::AnimateDeath(const World& world, float dt) {
    sprintTimer = 0.0f;
    UpdateState();
    UpdateAnimation(dt);
    UpdateMovement(world, dt);
}

static const Color HEAL_COLOR = { 110, 255, 110, 255 }; // light green, readable on the foliage

void Player::Draw() {
    const SpriteSheet& sheet = *character.sprite;
    const Animation& anim = sheet.animations[(int)animState];

    Rectangle src = {
        currentFrame * sheet.frameWidth,
        anim.row * sheet.frameHeight,
        facingLeft ? -sheet.frameWidth : sheet.frameWidth, // negative width flips the sprite
        sheet.frameHeight
    };

    Rectangle dest = {
        getPosition().x,
        getPosition().y,
        sheet.frameWidth * sheet.scale,
        sheet.frameHeight * sheet.scale
    };

    // Bastion aura, under the hero
    if (character.passive == Passive::BASTION && isAlive()) {
        Rectangle box = getHitbox();
        Vector2 middle = { box.x + box.width / 2.0f, box.y + box.height / 2.0f };
        float radius = AuraRadius(getStats());
        DrawCircleV(middle, radius, Fade(ORANGE, 0.08f));
        DrawRing(middle, radius - 3.0f, radius, 0.0f, 360.0f, 64, Fade(ORANGE, 0.35f));
    }

    // Blink while invulnerable: faded, not hidden, so the hit animation stays readable. Invisible: a steady ghost.
    bool faded = isAlive() && invulnTimer > 0.0f && fmodf(invulnTimer, BLINK_PERIOD) < BLINK_PERIOD / 2.0f;
    const Color tint = isInvisible() && isAlive() ? Fade(WHITE, INVISIBLE_ALPHA) : faded ? Fade(WHITE, BLINK_ALPHA) : WHITE;

    DrawTexturePro(
        getTexture(),
        src,
        dest,
        {0, 0},
        0.0f,
        tint
    );

    if (shields > 0 && shieldTimer <= 0.0f && isAlive()) { // ready: a bubble around the hero
        Rectangle box = getHitbox();
        Vector2 middle = { box.x + box.width / 2.0f, box.y + box.height / 2.0f };
        float radius = std::max(box.width, box.height) * 0.65f;
        DrawCircleV(middle, radius, Fade(SKYBLUE, 0.15f));
        DrawRing(middle, radius - 3.0f, radius, 0.0f, 360.0f, 48, Fade(SKYBLUE, 0.7f));
    }

    if (barrier > 0.0f && isAlive()) { // Rampart's bubble or the Arcane Ward's dome, fading as it wears out
        Rectangle box = getHitbox();
        const Vfx vfx = character.passive == Passive::ARCANE_MASTERY ? Vfx::MANA_SHIELD : Vfx::SHIELD_BUBBLE;
        float alpha = std::min(1.0f, barrier / barrierFull);
        float scale = box.height * (vfx == Vfx::MANA_SHIELD ? 2.0f : 1.4f) / VfxSize(vfx).y; // the dome fills only the bottom of its frame
        Vector2 at = { box.x + box.width / 2.0f, VfxGround(vfx) > 0.0f ? box.y + box.height - VfxGround(vfx) * scale : box.y + box.height / 2.0f };
        VfxDraw(vfx, at, (float)GetTime(), scale, 0.0f, false, Fade(WHITE, 0.45f + 0.55f * alpha), true);
    }

    // Life steal: one green number that adds up the heals and fades after the last one
    if (shownHeal > 0.0f && healAge < HEAL_NUMBER_TIME) {
        const char* text = shownHeal < 10.0f ? TextFormat("+%.1f", shownHeal) : TextFormat("+%.0f", shownHeal);
        Rectangle box = getHitbox();
        float alpha = 1.0f - healAge / HEAL_NUMBER_TIME;
        int x = (int)(box.x + box.width / 2.0f) - MeasureText(text, HEAL_NUMBER_FONT) / 2;
        int y = (int)box.y - HEAL_NUMBER_FONT - 8;
        DrawText(text, x + 2, y + 2, HEAL_NUMBER_FONT, Fade(BLACK, alpha));
        DrawText(text, x, y, HEAL_NUMBER_FONT, Fade(HEAL_COLOR, alpha));
    }

    if (showDebug) {
        DrawRectangleLinesEx(dest, 1.0f, GREEN);
        DrawRectangleLinesEx(getHitbox(), 1.0f, RED);
    }
}

void Player::DrawGhost(Vector2 center, PlayerAnimState anim, float time, bool left, Color tint) const {
    const SpriteSheet& sheet = *character.sprite;
    const Animation& animation = sheet.animations[(int)anim];
    int frame = (int)(time / GHOST_FRAME_TIME) % animation.frameCount;

    Rectangle src = { frame * sheet.frameWidth, animation.row * sheet.frameHeight, left ? -sheet.frameWidth : sheet.frameWidth, sheet.frameHeight };
    Rectangle dest = {
        center.x - (sheet.hitbox.x + sheet.hitbox.width / 2.0f) * sheet.scale,
        center.y - (sheet.hitbox.y + sheet.hitbox.height / 2.0f) * sheet.scale,
        sheet.frameWidth * sheet.scale,
        sheet.frameHeight * sheet.scale
    };
    DrawTexturePro(getTexture(), src, dest, { 0, 0 }, 0.0f, tint);
}

void Player::UpdateAnimation(float dt) {
    const Animation& anim = character.sprite->animations[(int)animState];

    frameTime += dt;

    // The whole action, or the death, fits in its duration
    const bool dead = animState == PlayerAnimState::DEAD;
    float frameDuration = 0.1f;
    if (dead) frameDuration = PLAYER_DEATH_TIME / anim.frameCount;
    else if (animState == PlayerAnimState::HIT) frameDuration = PLAYER_HIT_TIME / anim.frameCount;
    else if (actionTimer > 0.0f) frameDuration = actionDuration / anim.frameCount;

    if (frameTime >= frameDuration) {
        frameTime -= frameDuration;
        currentFrame++;

        if (currentFrame >= anim.frameCount) {
            currentFrame = dead ? anim.frameCount - 1 : 0; // the body stays down
        }
    }
}

void Player::SetAnimState(PlayerAnimState newAnimState) {
    if (animState != newAnimState) {
        animState = newAnimState;
        currentFrame = 0; // reset to first frame of the new animation
        frameTime = 0.0f; // reset frame time for consistent animation timing
    }
}

void Player::UpdateState() {
    bool moving = IsKeyDown(KEY_RIGHT) != IsKeyDown(KEY_LEFT);
    bool running = sprintTimer > 0.0f;
    bool jumping = IsKeyPressed(KEY_SPACE);

    if (!isAlive()) {
        state = PlayerState::DEAD;
        SetAnimState(PlayerAnimState::DEAD);
        return;
    }

    if (hitTimer > 0.0f) {
        state = PlayerState::HIT;
        SetAnimState(PlayerAnimState::HIT);
        return;
    }

    if (actionTimer > 0.0f) {
        state = PlayerState::ATTACKING;
        SetAnimState(actionAnim); // back to the action after a hit
        return;
    }

    if (!isGrounded) {
        bool rising = getVelocity().y < 0.0f;
        state = rising ? PlayerState::JUMPING : PlayerState::FALLING;
        SetAnimState(rising ? PlayerAnimState::JUMP_START : PlayerAnimState::FALLING);
        return;
    }

    if (jumping) {
        state = PlayerState::JUMPING;
        SetAnimState(PlayerAnimState::JUMP_START);
        return;
    }

    if (moving) {
        if (running) {
            state = PlayerState::RUNNING;
            SetAnimState(PlayerAnimState::RUNNING);
        } else {
            state = PlayerState::WALKING;
            SetAnimState(PlayerAnimState::WALKING);
        }
        return;
    }

    state = PlayerState::IDLE;
    SetAnimState(PlayerAnimState::IDLE);
}

void Player::UpdateMovement(const World& world, float dt) {
    Vector2 vel = getVelocity();
    // Both arrows cancel out. A dead body only falls.
    float speed = getStats().speed * (1.0f + RAGE_SPEED * rage) * (sprintTimer > 0.0f ? SPRINT_SPEED : 1.0f);
    vel.x = isAlive() ? (float)(IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT)) * speed : 0.0f;

    if (dashTimer > 0.0f && isAlive()) vel.x = dashSpeed;

    // The action decides the facing while it lasts
    if (vel.x != 0.0f && actionTimer <= 0.0f) facingLeft = vel.x < 0.0f;

    // jump
    if (IsKeyPressed(KEY_SPACE) && isGrounded && isAlive()) {
        vel.y = -JUMP_SPEED;
        PlaySfx(Sfx::JUMP);
        isGrounded = false;
    }

    // The flight: she rises straight up to its height, then hangs in the air
    const bool gliding = glideTimer > 0.0f && isAlive();
    if (gliding) {
        const Rectangle box = getHitbox();
        vel.y = world.ground.y - (box.y + box.height) < GLIDE_HEIGHT ? -GLIDE_LIFT_SPEED : 0.0f;
    }

    // gravity
    if (!isGrounded && !gliding) vel.y += GRAVITY * dt;

    // apply movement
    setPosition({
        getPosition().x + vel.x * dt,
        getPosition().y + vel.y * dt
    });

    // Collision with ground after the move, so that a landing frame is never drawn in the ground.
    // Height only, the ground is infinite.
    Rectangle hb = getHitbox();
    float depth = hb.y + hb.height - world.ground.y;

    isGrounded = vel.y >= 0.0f && depth >= -GROUND_TOLERANCE;

    if (isGrounded) {
        Vector2 pos = getPosition();
        pos.y -= depth;
        setPosition(pos);

        vel.y = 0.0f;
    }

    setVelocity(vel);
}