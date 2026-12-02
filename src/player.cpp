#include "../include/player.hpp"
#include "../include/config.hpp"
#include <algorithm>
#include <cmath>


std::map<PlayerAnimState, Animation> Player::animations = {
    { PlayerAnimState::IDLE,        {1, 10} },
    { PlayerAnimState::WALKING,     {3, 10} },
    { PlayerAnimState::RUNNING,     {6, 10} },
    { PlayerAnimState::JUMP_START,  {10, 6} },
    { PlayerAnimState::JUMP_AIR,    {11, 4} },
    { PlayerAnimState::FALLING,     {12, 3} },
    { PlayerAnimState::GRAB,        {15, 7} },
    { PlayerAnimState::CLIMB,       {16, 11} },
    { PlayerAnimState::ATTACK1,     {17, 3} },
    { PlayerAnimState::ATTACK2,     {19, 6} },
    { PlayerAnimState::ATTACK3,     {21, 12} },
    { PlayerAnimState::DASH,        {5, 5} },
    { PlayerAnimState::LANDING,     {8, 7} },
    { PlayerAnimState::HIT,         {23, 6} },
    { PlayerAnimState::DEAD,        {24, 23} }
};

Player::Player(const Character& c, Vector2 pos, Vector2 vel, Texture2D tex, Stats s) 
    : Entity(pos, vel, tex, s), xp(0.0f), currentFrame(0), frameTime(0.0f), character(c), state(PlayerState::IDLE), animState(PlayerAnimState::IDLE){
        setHitboxShape(HITBOX_OFFSET_X * PLAYER_SCALE, HITBOX_OFFSET_Y * PLAYER_SCALE, HITBOX_WIDTH * PLAYER_SCALE, HITBOX_HEIGHT * PLAYER_SCALE);
};

void Player::Reset(Vector2 pos, Stats s) {
    setPosition(pos);
    setVelocity({0.0f, 0.0f});
    setStats(s);
    xp = 0.0f;
    actionTimer = 0.0f;
    dashTimer = 0.0f;
    level = 1;
    isGrounded = false;
    facingLeft = false;
    invulnTimer = 0.0f;
    state = PlayerState::IDLE;
    SetAnimState(PlayerAnimState::IDLE);
}

void Player::TakeDamage(float amount) {
    if (!isAlive() || invulnTimer > 0.0f) return;

    // A dodge also starts the invulnerability, or a lasting contact would hit on the next frame
    invulnTimer = INVULN_TIME;

    Stats s = getStats();
    if (GetRandomValue(0, 999) < (int)(s.dodge * 1000.0f)) return;

    s.currentHealth = std::max(0.0f, s.currentHealth - amount);
    setStats(s);
}

void Player::Heal(float amount) {
    Stats s = getStats();
    s.currentHealth = std::min(s.maxHealth, s.currentHealth + amount);
    setStats(s);
}

void Player::OnKill() {
    switch (character.passive) {
        case Passive::LIFE_STEAL:
            if (isAlive()) Heal(LifeStealHeal(getStats())); // a hit taken in the same frame can be lethal
            break;
    }
}

void Player::PlayAction(PlayerAnimState anim, bool left, float duration) {
    facingLeft = left;
    actionTimer = duration;
    actionDuration = duration;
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

void Player::SpendMana(float amount) {
    Stats s = getStats();
    s.currentMana = std::max(0.0f, s.currentMana - amount);
    setStats(s);
}

int Player::XpForNextLevel() const {
    return XP_BASE + XP_GROWTH * (level - 1);
}

void Player::LevelUp(Stats upgraded) {
    xp -= XpForNextLevel();
    level++;
    setStats(upgraded);
}

void Player::Update(const World& world, float dt) {
    invulnTimer = std::max(0.0f, invulnTimer - dt);
    actionTimer = std::max(0.0f, actionTimer - dt);
    dashTimer = std::max(0.0f, dashTimer - dt);

    Heal(getStats().regen * dt);

    Stats s = getStats();
    s.currentMana = std::min(s.maxMana, s.currentMana + s.manaRegen * dt);
    setStats(s);

    UpdateState();
    UpdateAnimation(dt);
    UpdateMovement(world, dt);
}

void Player::Draw() {
    Animation anim = animations[animState];

    Rectangle src = {
        currentFrame * FRAME_SIZE,
        anim.row * FRAME_SIZE,
        facingLeft ? -FRAME_SIZE : FRAME_SIZE, // negative width flips the sprite
        FRAME_SIZE
    };

    Rectangle dest = {
        getPosition().x,
        getPosition().y,
        FRAME_SIZE * PLAYER_SCALE,
        FRAME_SIZE * PLAYER_SCALE
    };

    // Blink while invulnerable
    bool hidden = isAlive() && invulnTimer > 0.0f && fmodf(invulnTimer, BLINK_PERIOD) < BLINK_PERIOD / 2.0f;

    if (!hidden) {
        DrawTexturePro(
            getTexture(),
            src,
            dest,
            {0, 0},
            0.0f,
            WHITE
        );
    }

    // DEBUGGING SECTION //
    DrawRectangleLinesEx(dest, 1.0f, GREEN);
    DrawRectangleLinesEx(getHitbox(), 1.0f, RED);
}

void Player::UpdateAnimation(float dt) {
    const Animation& anim = animations.at(animState);

    frameTime += dt;

    // The whole action fits in its duration
    const float frameDuration = actionTimer > 0.0f ? actionDuration / anim.frameCount : 0.1f;

    if (frameTime >= frameDuration) {
        frameTime -= frameDuration;
        currentFrame++;

        if (currentFrame >= anim.frameCount) {
            currentFrame = 0;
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
    bool moving = IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_LEFT);
    bool running = IsKeyDown(KEY_LEFT_SHIFT);
    bool jumping = IsKeyPressed(KEY_SPACE);

    if (!isAlive()) {
        state = PlayerState::DEAD;
        SetAnimState(PlayerAnimState::DEAD);
        return;
    }

    if (actionTimer > 0.0f) {
        state = PlayerState::ATTACKING;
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
    vel.x = 0.0f;

    // Collision with ground: height only, the ground is infinite
    Rectangle hb = getHitbox();
    float depth = hb.y + hb.height - world.ground.y;

    isGrounded = vel.y >= 0.0f && depth >= -GROUND_TOLERANCE;

    if (isGrounded) {
        Vector2 pos = getPosition();
        pos.y -= depth;
        setPosition(pos);

        vel.y = 0.0f;
    }

    // Find a formula for speed
    if (IsKeyDown(KEY_RIGHT)) vel.x = getStats().speed;
    if (IsKeyDown(KEY_LEFT))  vel.x = -getStats().speed;

    if (dashTimer > 0.0f) vel.x = dashSpeed;

    // The action decides the facing while it lasts
    if (vel.x != 0.0f && actionTimer <= 0.0f) facingLeft = vel.x < 0.0f;

    // jump
    if (IsKeyPressed(KEY_SPACE) && isGrounded) {
        vel.y = -800.0f;
        isGrounded = false;
    }

    // gravity
    if(!isGrounded) vel.y += 2000.0f * dt;

    setVelocity(vel);

    // apply movement
    setPosition({
        getPosition().x + vel.x * dt,
        getPosition().y + vel.y * dt
    });
}