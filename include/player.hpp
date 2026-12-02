#pragma once

#include "character.hpp"
#include "entity.hpp"
#include <map>

// ─────────────────────────────────────────────
// ─────────────────────────────────────────────────────────────
//  Sprite Sheet Layout  (128 × 128 px per frame)
constexpr float FRAME_SIZE = 128.0f;
// ─────────────────────────────────────────────────────────────
//  Row  0  – Icon                           (  1 frame )
//  Row  1  – Idle                           ( 10 frames)
//  Row  2  – Turn left (idle)               (  4 frames)
//  Row  3  – Walk right                     ( 10 frames)
//  Row  4  – Turn left (walking)            (  4 frames)
//  Row  5  – Dash right                     (  5 frames)
//  Row  6  – Run right                      ( 10 frames)
//  Row  7  – Turn left (running)            (  4 frames)
//  Row  8  – Landing                        (  7 frames)
//  Row  9  – Slide right                    (  8 frames)
//  Row 10  – Jump (start)                   (  6 frames)
//  Row 11  – Jump (air)                     (  4 frames)
//  Row 12  – Falling                        (  3 frames)
//  Row 13  – Wall slide (left)              (  4 frames)
//  Row 14  – Wall jump                      (  4 frames)
//  Row 15  – Grab platform (right)          (  7 frames)
//  Row 16  – Climb platform (right)         ( 11 frames)
//  Row 17  – Attack 1                       (  3 frames)
//  Row 18  – End attack 1                   (  4 frames)
//  Row 19  – Attack 2                       (  6 frames)
//  Row 20  – End attack 2                   (  4 frames)
//  Row 21  – Attack 3                       ( 12 frames)
//  Row 22  – End attack 3                   (  6 frames)
//  Row 23  – Hit                            (  6 frames)
//  Row 24  – Death                          ( 23 frames)
// ─────────────────────────────────────────────────────────────
constexpr float PLAYER_SCALE = 3.0f;
constexpr float HITBOX_SCALE = 0.25f;

// Absorbs float rounding so that a resting player stays grounded (pixels)
constexpr float GROUND_TOLERANCE = 0.5f;

constexpr float HITBOX_WIDTH  = FRAME_SIZE * HITBOX_SCALE;
constexpr float HITBOX_HEIGHT = FRAME_SIZE * HITBOX_SCALE;

constexpr float HITBOX_OFFSET_X = (FRAME_SIZE - HITBOX_WIDTH) / 2.0f;
constexpr float HITBOX_OFFSET_Y = (FRAME_SIZE - HITBOX_HEIGHT) / 2.0f;


enum class PlayerAnimState {
    IDLE,
    WALKING,
    RUNNING,
    JUMP_START,
    JUMP_AIR,
    FALLING,
    WALL_SLIDE,
    WALL_JUMP,
    GRAB,
    CLIMB,
    ATTACK1,
    ATTACK2,
    ATTACK3,
    DASH,
    LANDING,
    HIT,
    DEAD
};

enum class PlayerState {
    IDLE,
    WALKING,
    RUNNING,
    JUMPING,
    FALLING,
    WALL,
    ATTACKING,
    HIT,
    DEAD
};

struct Animation {
    int row;
    int frameCount;
};

class Player : public Entity {
private:
    float           xp;
    int             level = 1;
    int             currentFrame;
    float           frameTime;  // delta time raylib provides for animation timing
    bool            isGrounded = false;
    bool            facingLeft = false;
    Character       character;
    float           actionTimer = 0.0f;   // seconds of attack or ability animation left
    float           actionDuration = 0.0f;
    float           dashTimer = 0.0f;
    float           dashSpeed = 0.0f;
    float           invulnTimer = 0.0f; // seconds of invulnerability left
    PlayerState     state;      // logic state
    PlayerAnimState animState;  // rendering state
    
    static std::map<PlayerAnimState, Animation> animations;

public:
    Player(const Character& c, Vector2 pos, Vector2 vel, Texture2D tex, Stats s);
    ~Player() = default;

    void SetAnimState(PlayerAnimState newAnimState);
    void Reset(Vector2 pos, Stats s);
    void TakeDamage(float amount);
    void Heal(float amount);
    void OnKill(); // triggers the passive

    // Plays an attack or ability animation toward the given side
    void PlayAction(PlayerAnimState anim, bool left, float duration);
    void Dash(float speed, float duration);
    void MakeInvulnerable(float duration);
    void SpendMana(float amount);
    inline bool isFacingLeft() const { return facingLeft; }
    inline AttackClass getAttackClass() const { return character.attackClass; }
    inline const Character& getCharacter() const { return character; }

    inline void AddXp(float amount) { xp += amount * getStats().xpGain; }
    inline float getXp() const { return xp; }
    inline int getLevel() const { return level; }
    int XpForNextLevel() const;
    inline bool CanLevelUp() const { return xp >= XpForNextLevel(); }
    void LevelUp(Stats upgraded);

    void Update(const World& world, float dt) override;
    void Draw() override;

private:
    void UpdateState();
    void UpdateAnimation(float dt);
    void UpdateMovement(const World& world, float dt);
};