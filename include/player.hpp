#pragma once

#include "character.hpp"
#include "entity.hpp"
#include <algorithm>

// Absorbs float rounding so that a resting player stays grounded (pixels)
constexpr float GROUND_TOLERANCE = 0.5f;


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
    PlayerAnimState actionAnim = PlayerAnimState::IDLE; // animation of the running action
    float           hitTimer = 0.0f;    // seconds of hit animation left
    float           dashTimer = 0.0f;
    float           dashSpeed = 0.0f;
    float           sprintTimer = 0.0f;    // seconds of sprint left
    float           sprintCooldown = 0.0f; // seconds before the next sprint
    float           invulnTimer = 0.0f; // seconds of invulnerability left
    int             shields = 0;        // Shield items found in chests
    float           shieldTimer = 0.0f; // seconds before the shield blocks again
    float           barrier = 0.0f;      // damage absorbed before the health, Rampart
    float           barrierTimer = 0.0f; // seconds before the barrier fades
    float           shownHeal = 0.0f;   // healed since the green number appeared
    float           healAge = 0.0f;     // seconds since the last heal of that number
    float           manaSpent = 0.0f;   // over the run, for the Resonance of the wizard
    PlayerState     state;      // logic state
    PlayerAnimState animState;  // rendering state


public:
    Player(const Character& c, Vector2 pos, Vector2 vel, Texture2D tex, Stats s);
    ~Player() = default;

    void SetAnimState(PlayerAnimState newAnimState);
    // Starts a new run with this character, its sprite sheet and its base stats
    void Reset(const Character& c, Texture2D tex, Vector2 pos);
    void TakeDamage(float amount);
    float Heal(float amount); // returns the health really gained, under the maximum
    void OnHit(float dealt); // damage really dealt to an enemy, triggers the passive
    void HealShown(float amount); // a heal shown as a green number over the hero

    // Plays an attack or ability animation toward the given side
    void PlayAction(PlayerAnimState anim, bool left, float duration);
    void Dash(float speed, float duration);
    void MakeInvulnerable(float duration);
    void SpendMana(float amount);
    inline void AddShield() { shields++; }
    inline int getShields() const { return shields; }
    inline void RaiseBarrier(float amount, float time) { barrier = std::max(barrier, amount); barrierTimer = time; }
    inline bool hasBarrier() const { return barrier > 0.0f; }
    inline int getResonance() const { return (int)(manaSpent / ARCANE_RESONANCE_MANA); } // stacks earned so far
    void RestoreMana(float amount);
    inline bool isFacingLeft() const { return facingLeft; }
    inline AttackClass getAttackClass() const { return character.attackClass; }
    inline const Character& getCharacter() const { return character; }

    inline void AddXp(float amount) { xp += amount * getStats().xpGain; }
    inline float getXp() const { return xp; }
    inline int getLevel() const { return level; }
    int XpForNextLevel() const;
    inline bool CanLevelUp() const { return xp >= XpForNextLevel(); }
    void LevelUp(Stats upgraded);

    float SprintCooldownTotal() const; // shorter as the speed grows
    inline float getSprintCooldown() const { return sprintCooldown; }
    inline bool isSprinting() const { return sprintTimer > 0.0f; }

    void Update(const World& world, float dt) override;
    // After death: plays the death animation and lets the body fall, nothing else
    void AnimateDeath(const World& world, float dt);
    void Draw() override;
    // The hero's sprite elsewhere, its hitbox centered on center: Phantom Dance's clone
    void DrawGhost(Vector2 center, PlayerAnimState anim, float time, bool left, Color tint) const;

private:
    void UpdateState();
    void UpdateAnimation(float dt);
    void UpdateMovement(const World& world, float dt);
};