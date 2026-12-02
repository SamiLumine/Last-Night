#pragma once

// Every balance constant of the game lives here.

// Player
constexpr float PLAYER_MAX_HEALTH = 100.0f;
constexpr float PLAYER_SPEED      = 300.0f; // pixels per second
constexpr float PLAYER_DAMAGE     = 40.0f;
constexpr float ATTACK_INTERVAL   = 0.28f;  // seconds between two shots
constexpr float PICKUP_RADIUS     = 90.0f;
constexpr float LIFE_STEAL        = 0.0005f; // share of every damage dealt healed back, spells included. Passive of the swordsman.
                                            // No cap, so it stays tiny: at 0.1 %, 4 to 10 % of simulated runs never ended
constexpr float SWORDSMAN_ARMOR   = 0.2f;   // share of the damage blocked: melee heroes fight up close
constexpr float CRIT_CHANCE       = 0.03f;  // base chance of a critical hit
constexpr float WIZARD_DAMAGE          = 40.0f;
constexpr float WIZARD_ATTACK_INTERVAL = 0.3f;
constexpr float WIZARD_CRIT_CHANCE     = 0.08f;
constexpr float WIZARD_CAST_TIME       = 0.3f;  // seconds, the cast animation of a bolt
constexpr float ARCANE_BURST_DAMAGE    = 1.0f;  // ratio of the attack damage, passive of the wizard
constexpr float ARCANE_BURST_RADIUS    = 110.0f;
constexpr float ARCANE_BURST_TIME      = 0.25f; // seconds, drawing only
constexpr float CRIT_DAMAGE       = 1.5f;   // base damage multiplier of a critical hit
constexpr float INVULN_TIME       = 0.5f; // seconds without damage after a hit
constexpr float BLINK_PERIOD      = 0.1f; // seconds, sprite hidden half of the period

static_assert(PLAYER_MAX_HEALTH > 0.0f, "the player must start alive");
static_assert(BLINK_PERIOD > 0.0f && BLINK_PERIOD <= INVULN_TIME, "the blink must fit in the invulnerability");

// Enemies
constexpr int   MAX_ENEMIES           = 200;
constexpr float ENEMY_RADIUS          = 20.0f;
constexpr float ENEMY_SPEED           = 140.0f; // pixels per second
constexpr float ENEMY_SPEED_VARIATION = 0.3f;   // each enemy gets +/- this ratio
constexpr int   ENEMY_AIM_SPREAD      = 40;     // pixels around the player center, avoids a single stack
constexpr float ENEMY_DAMAGE          = 10.0f;
constexpr float ENEMY_HEALTH          = 50.0f;
constexpr float ENEMY_HEALTH_DOUBLING  = 110.0f; // seconds of run to double the health of new enemies
constexpr float ENEMY_DAMAGE_DOUBLING  = 240.0f; // same, for the contact damage
constexpr float ENEMY_HEALTH_VARIATION = 0.3f;  // +/- this ratio, so that any damage increase matters
constexpr int   ENEMY_XP              = 1;
constexpr float ENEMY_FLASH_TIME       = 0.12f;   // seconds in red after a hit
constexpr float ENEMY_DESPAWN_DISTANCE = 1500.0f; // farther enemies are recycled

// Spawner: enemies per second = START + GROWTH * time + ACCEL * time * time
constexpr float SPAWN_RATE_START  = 0.5f;
constexpr float SPAWN_RATE_GROWTH = 0.003f;   // added per second of run
constexpr float SPAWN_RATE_ACCEL  = 0.00002f; // keeps late runs dangerous as the player grows
constexpr float SPAWN_MARGIN      = 60.0f; // pixels outside the screen

static_assert(SPAWN_RATE_START > 0.0f && SPAWN_RATE_GROWTH >= 0.0f && SPAWN_RATE_ACCEL >= 0.0f, "invalid spawn rate");
static_assert(SPAWN_MARGIN > ENEMY_RADIUS, "enemies must appear off screen");
static_assert(ENEMY_SPEED_VARIATION >= 0.0f && ENEMY_SPEED_VARIATION < 1.0f, "every enemy must move forward");

// Combat
constexpr int   MAX_PROJECTILES     = 64;
constexpr int   MAX_GEMS            = 256;
constexpr int   MAX_BURSTS          = 16;
constexpr float ATTACK_RANGE        = 700.0f;
constexpr float ATTACK_INTERVAL_MIN = 0.1f;
constexpr float PROJECTILE_SPEED    = 700.0f;
constexpr float PROJECTILE_RADIUS   = 8.0f;
constexpr float PROJECTILE_LIFETIME = 1.2f;
constexpr float MELEE_REACH         = 150.0f; // in front of the player center, matches the slash drawn in the sprite
constexpr float MELEE_BACK          = 30.0f;  // behind the player center
constexpr float MELEE_TOP           = 90.0f;
constexpr float MELEE_BOTTOM        = 60.0f;
constexpr float MELEE_KNOCKBACK     = 600.0f; // pixels per second, fades out
constexpr float KNOCKBACK_DAMPING   = 8.0f;   // per second, the push covers about KNOCKBACK / DAMPING pixels
constexpr float MELEE_ANIM_TIME     = 0.2f;   // seconds, shortened when attacking faster
constexpr float GEM_RADIUS          = 10.0f;
constexpr float GEM_FALL_SPEED      = 300.0f;

static_assert(MAX_PROJECTILES * ATTACK_INTERVAL_MIN > PROJECTILE_LIFETIME, "the projectile pool can run out");
static_assert(ATTACK_INTERVAL >= ATTACK_INTERVAL_MIN, "invalid attack interval");

// Mana and abilities
constexpr float PLAYER_MAX_MANA     = 100.0f;
constexpr float PLAYER_MANA_REGEN   = 5.0f; // per second
constexpr int   ABILITY_SLOTS       = 3;
constexpr int   ABILITY_LEVELS      = 10;   // an ability choice every this many levels
constexpr float ABILITY_LEVEL_BONUS = 0.4f; // damage added by each ability level, as a ratio

// Damage numbers
constexpr int   MAX_POPUPS        = 48;
constexpr float POPUP_LIFETIME    = 0.7f;  // seconds
constexpr float POPUP_MERGE_TIME  = 0.4f;  // hits on the same enemy within this delay add up
constexpr float POPUP_RISE_SPEED  = 60.0f; // pixels per second
constexpr int   POPUP_FONT_MIN    = 20;
constexpr int   POPUP_FONT_MAX    = 44;
constexpr int   POPUP_FONT_STEP   = 4;     // bigger at each merged hit

static_assert(MAX_POPUPS > 0 && POPUP_MERGE_TIME <= POPUP_LIFETIME, "invalid damage numbers");

// Progression: XP for the next level = BASE + GROWTH * (level - 1)
constexpr int   XP_BASE               = 5;
constexpr int   XP_GROWTH             = 2;
constexpr int   UPGRADE_COUNT         = 8; // size of the upgrade table
constexpr int   UPGRADE_CHOICES       = 3;
constexpr float UPGRADE_CRIT_CHANCE   = 0.1f;
constexpr float UPGRADE_CRIT_DAMAGE   = 0.25f;
constexpr float CRIT_CHANCE_MAX       = 0.75f;
constexpr float UPGRADE_COOLDOWN      = 0.88f; // ability cooldown multiplier
constexpr float COOLDOWN_MIN          = 0.4f;
constexpr float UPGRADE_MANA_REGEN    = 1.5f;  // mana per second
constexpr float UPGRADE_DAMAGE        = 10.0f;
constexpr float UPGRADE_ATTACK_FACTOR = 0.91f; // attack interval multiplier
constexpr float UPGRADE_SPEED         = 15.0f;
constexpr float UPGRADE_DODGE         = 0.2f; // chance to ignore a hit
constexpr float DODGE_MAX             = 0.8f;
constexpr float UPGRADE_ARMOR         = 0.1f; // share of the damage blocked
constexpr float ARMOR_MAX             = 0.5f;
constexpr float UPGRADE_MAX_HEALTH    = 25.0f;
constexpr float UPGRADE_REGEN         = 0.4f;  // health per second
constexpr float UPGRADE_PICKUP_RADIUS = 50.0f;
constexpr float UPGRADE_XP_GAIN       = 0.3f;

static_assert(XP_BASE > 0 && XP_GROWTH >= 0, "a level must cost XP");
