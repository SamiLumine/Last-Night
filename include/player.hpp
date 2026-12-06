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

enum class HealSource { REGEN, LIFE_STEAL, AURA, TAUNT, LEVEL, MANA, COUNT };

// What happened over a run, shown on the game over screen
struct RunTally {
    int   kills = 0;
    float dealt = 0.0f;      // damage that really landed, overkill excluded
    float biggestHit = 0.0f; // as its number showed, overkill included
    float taken = 0.0f;      // health lost
    float absorbed = 0.0f;   // by a barrier or a spell shield
    int   avoided = 0;       // hits dodged or blocked by the Shield item
    float healed[(int)HealSource::COUNT] = {};
    float manaSpent = 0.0f;  // also feeds the Resonance of the wizard
    int   elites = 0;        // kills by rank and kind, for the achievements
    int   bosses = 0;
    int   summoners = 0;
    int   flightKills = 0;   // while the archer flies with Wings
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
    int             whetstones = 0;     // Whetstone items found in chests
    float           shieldTimer = 0.0f; // seconds before the shield blocks again
    float           barrier = 0.0f;      // damage absorbed before the health, Rampart
    float           barrierTimer = 0.0f; // seconds before the barrier fades
    float           barrierFull = 0.0f;  // the barrier's size at its fullest, for its drawing
    float           shownHeal = 0.0f;   // healed since the green number appeared
    float           healAge = 0.0f;     // seconds since the last heal of that number
    RunTally        tally;
    int             rage = 0;           // Bloodthirst: one stack per kill, up to RAGE_MAX
    float           focusTimer = 0.0f;  // seconds of Eagle Eye left
    float           retributionTimer = 0.0f; // seconds of the knight's Retribution left...
    int             retribution = 0;    // ...and the hits taken since it started
    float           thornsTimer = 0.0f; // seconds of the Taunt's thorns left
    float           invisibleTimer = 0.0f; // seconds of the wizard's Invisibility left
    float           glideTimer = 0.0f;  // seconds of the archer's flight left, Wings
    float           bloodMoonTimer = 0.0f; // seconds of Crimson Moon's stronger life steal left
    float           counterTimer = 0.0f; // seconds of Counter Stance left...
    int             counters = 0;       // ...and the hits parried not struck back yet
    float           cooldownRefund = 0.0f; // seconds the abilities' cooldowns lose at their next update, the archer's critical arrows
    PlayerState     state;      // logic state
    PlayerAnimState animState;  // rendering state


public:
    Player(const Character& c, Vector2 pos, Vector2 vel, Texture2D tex, Stats s);
    ~Player() = default;

    void SetAnimState(PlayerAnimState newAnimState);
    // Starts a new run with this character, its sprite sheet and its base stats
    void Reset(const Character& c, Texture2D tex, Vector2 pos);
    void TakeDamage(float amount);
    float Heal(float amount, HealSource source); // returns the health really gained, under the maximum
    void OnHit(float dealt); // damage really dealt to an enemy, triggers the passive
    void HealShown(float amount, HealSource source); // a heal shown as a green number over the hero
    // damage: as shown, landed: without the overkill
    void CountHit(float damage, float landed, bool kill);
    void CountKill(bool elite, bool boss, bool summoner); // once per foe killed
    inline const RunTally& getTally() const { return tally; }

    // Plays an attack or ability animation toward the given side
    void PlayAction(PlayerAnimState anim, bool left, float duration);
    void Dash(float speed, float duration);
    void MakeInvulnerable(float duration);
    void SpendMana(float amount);
    inline void AddShield() { shields++; }
    inline int getShields() const { return shields; }
    inline void AddWhetstone() { whetstones++; }
    inline int getWhetstones() const { return whetstones; }
    inline void RaiseBarrier(float amount, float time) { barrier = std::max(barrier, amount); barrierFull = amount; barrierTimer = time; }
    // Adds up to the cap, the timer starts again: the wizard's Arcane Ward
    inline void AddBarrier(float amount, float cap, float time) { barrier = std::max(barrier, std::min(cap, barrier + amount)); barrierFull = cap; barrierTimer = time; }
    inline bool hasBarrier() const { return barrier > 0.0f; }
    inline float getBarrier() const { return barrier; }
    inline int getRage() const { return rage; }
    // What the passive grows with, for its badge and the stats panel: Rage, Resonance, or the archer's level for her armor pierce
    inline int getPassiveStacks() const { return character.passive == Passive::BLOODTHIRST ? rage : character.passive == Passive::EXPLOSIVE_ARROWS ? level : getResonance(); }
    float AttackInterval() const; // seconds between two attacks, with the Rage and Eagle Eye
    inline float CritDamage() const { return getStats().critDamage + (focusTimer > 0.0f ? FOCUS_CRIT_DAMAGE : 0.0f); } // with Eagle Eye
    inline void StartFocus(float time) { focusTimer = time; }
    inline bool isFocused() const { return focusTimer > 0.0f; }
    inline void StartRetribution(float time) { retributionTimer = time; retribution = 0; }
    inline bool isRetributing() const { return retributionTimer > 0.0f; }
    inline int getRetribution() const { return retribution; }
    inline float RetributionBonus() const { return retributionTimer > 0.0f ? 1.0f + RETRIBUTION_PER_HIT * retribution : 1.0f; } // all his damage
    inline void StartThorns(float time) { thornsTimer = time; }
    inline bool hasThorns() const { return thornsTimer > 0.0f; }
    inline float getThorns() const { return thornsTimer; } // seconds left
    inline void StartInvisibility(float time) { invisibleTimer = time; MakeInvulnerable(time); }
    inline bool isInvisible() const { return invisibleTimer > 0.0f; }
    inline void StartGlide(float time) { glideTimer = time; } // the archer's Wings
    inline bool isGliding() const { return glideTimer > 0.0f; }
    inline void StartBloodMoon(float time) { bloodMoonTimer = time; }
    inline bool hasBloodMoon() const { return bloodMoonTimer > 0.0f; }
    inline void StartCounter(float time) { counterTimer = time; counters = 0; }
    inline bool isCountering() const { return counterTimer > 0.0f; }
    inline int TakeCounters() { int n = counters; counters = 0; return n; }
    inline void RefundCooldowns(float seconds) { cooldownRefund += seconds; }
    inline float TakeCooldownRefund() { float refund = cooldownRefund; cooldownRefund = 0.0f; return refund; }
    // Share of the enemy armor ignored: the archer's Explosive Arrows, grows with the level
    inline float ArmorPierce() const { return character.passive == Passive::EXPLOSIVE_ARROWS ? std::min(ARCHER_PIERCE_MAX, ARCHER_PIERCE_PER_LEVEL * level) : 0.0f; }
    inline float DodgeCap() const { return getStats().dodgeMax - RAGE_DODGE_CAP * rage; } // the hero's, lowered by the Rage
    inline int getResonance() const { return (int)(tally.manaSpent / ARCANE_RESONANCE_MANA); } // stacks earned so far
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