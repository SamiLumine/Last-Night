#pragma once

#include "raylib.h"
#include "background.hpp"
#include "world.hpp"

inline bool showDebug = false; // sprite, hitbox and ground rectangles, toggled with F1

struct Stats {
    float maxHealth;
    float currentHealth;
    float speed;
    float dodge;          // chance to ignore a hit, 0 to 1
    float attackDamage;
    float attackInterval; // seconds
    float pickupRadius;
    float regen;          // health per second
    float xpGain;         // experience multiplier
    float maxMana;
    float currentMana;
    float manaRegen;       // per second
    float abilityCooldown; // multiplier
    float critChance;      // 0 to 1
    float critDamage;      // damage multiplier
    float armor;           // share of the damage blocked, 0 to 1
    float invulnTime;      // seconds without damage after a hit
    // Caps of each hero: dodge and crits are the archer's signature
    float dodgeMax;
    float critChanceMax;
    float critDamageMax;
};

class Entity {
    private: 
        Vector2     position;
        Vector2     velocity;
        Texture2D   texture;
        Stats       stats;
        Rectangle   hitbox{};

    public:
        Entity(Vector2 pos, Vector2 vel, Texture2D tex, Stats s) 
            : position(pos), velocity(vel), texture(tex), stats(s) {}
        
        // The texture is owned and unloaded by the caller
        virtual ~Entity() = default;

        // Delete copy constructor and assignment operator to prevent copying
        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;

        virtual void Update(const World& world, float dt) = 0;
        virtual void Draw() = 0;

        // Getters and setters
        inline Vector2 getPosition() const { return position; }
        inline void setPosition(Vector2 pos) { position = pos; }

        inline Vector2 getVelocity() const { return velocity; }
        inline void setVelocity(Vector2 vel) { velocity = vel; }

        inline Texture2D getTexture() const { return texture; }
        inline void setTexture(Texture2D tex) { texture = tex; }

        inline Stats getStats() const { return stats; }
        inline void setStats(Stats s) { stats = s; }

        inline bool isAlive() const { return stats.currentHealth > 0; }

        // Hitbox related methods
        inline Rectangle getHitbox() const {
            return { position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height };
        }

        inline void setHitboxShape(float offsetX, float offsetY, float w, float h) {
            hitbox = { offsetX, offsetY, w, h };
        }

        bool CollidesWith(const Entity& other) const {
            return CheckCollisionRecs(getHitbox(), other.getHitbox());
        }
};
