#pragma once

// Every balance constant of the game lives here.

// Player, shared by every hero
constexpr float PICKUP_RADIUS     = 90.0f;
constexpr float CRIT_DAMAGE       = 1.5f;   // base damage multiplier of a critical hit
constexpr float BLINK_PERIOD      = 0.1f; // seconds, sprite faded half of the period
constexpr float BLINK_ALPHA       = 0.35f; // opacity of the faded half
constexpr float INVISIBLE_ALPHA   = 0.3f;  // opacity of the invisible wizard
constexpr float GRAVITY           = 2000.0f; // pixels per second squared
constexpr float JUMP_SPEED        = 800.0f;  // pixels per second, a jump peaks at JUMP_SPEED² / (2 GRAVITY) = 160 px
// Sprint (Shift): every hero has it, outside the ability slots
constexpr float SPRINT_SPEED      = 1.6f;    // speed multiplier
constexpr float SPRINT_TIME       = 1.5f;    // seconds
constexpr float SPRINT_COOLDOWN   = 8.0f;    // seconds, at the hero's base speed
constexpr float SPRINT_COOLDOWN_PER_SPEED = 0.04f; // seconds removed per point of speed gained: 0.6 s per Agility
constexpr float SPRINT_COOLDOWN_MIN = 3.0f;
constexpr float PLAYER_HIT_TIME   = 0.3f;    // seconds of the hit animation, visual only: the hero keeps moving and attacking
constexpr float PLAYER_DEATH_TIME = 1.2f;    // seconds of death animation before the game over screen
static_assert(SPRINT_TIME < SPRINT_COOLDOWN_MIN, "a sprint must end before it can start again");

// Base stats of each hero: its own profile, not tied to melee or ranged.
// Swordsman: sturdy and steady
constexpr float SWORDSMAN_MAX_HEALTH     = 120.0f;
constexpr float SWORDSMAN_SPEED          = 300.0f; // pixels per second
constexpr float SWORDSMAN_DODGE          = 0.0f;   // chance to ignore a hit
constexpr float SWORDSMAN_DAMAGE         = 65.0f;
constexpr float SWORDSMAN_ATTACK_INTERVAL = 0.28f; // seconds between two attacks
constexpr float SWORDSMAN_REGEN          = 0.0f;   // health per second. More fed the life steal loop: endless runs
constexpr float SWORDSMAN_CRIT_CHANCE    = 0.03f;
constexpr float SWORDSMAN_ARMOR          = 0.2f;   // share of the damage blocked
constexpr float SWORDSMAN_INVULN_TIME    = 0.25f;  // seconds without damage after a hit: short, the life steal heals between hits
// Added at each level up: the swordsman grows sturdier
constexpr float SWORDSMAN_GROWTH_HEALTH  = 3.0f;
constexpr float SWORDSMAN_GROWTH_ARMOR   = 0.005f;
constexpr float SWORDSMAN_GROWTH_DAMAGE  = 1.0f;
constexpr float SWORDSMAN_GROWTH_CRIT    = 0.0f;
constexpr float SWORDSMAN_GROWTH_DODGE   = 0.0f;
// Caps: dodge and crits are the archer's signature
constexpr float SWORDSMAN_DODGE_MAX       = 0.4f;
constexpr float SWORDSMAN_CRIT_CHANCE_MAX = 0.6f;
constexpr float SWORDSMAN_CRIT_DAMAGE_MAX = 2.25f; // three Precision picks above the base
constexpr float LIFE_STEAL        = 0.012f; // share of every damage dealt healed back, spells included. Passive of the swordsman.
                                             // No cap: the final damage reduction of late enemies stops it from making runs endless
// Rage, the other half of the swordsman's Bloodthirst: each kill adds a stack, kept for the run
constexpr int   RAGE_MAX          = 1000;    // stacks: about 10 minutes of kills in simulation
constexpr float RAGE_DAMAGE       = 0.00025f; // damage per stack, spells included: +25% at the cap. More fed the life steal: endless runs
constexpr float RAGE_ATTACK_SPEED = 0.00015f; // attack speed per stack: +15% at the cap
constexpr float RAGE_SPEED        = 0.0001f;  // move speed per stack: +10% at the cap
constexpr float RAGE_DODGE_CAP    = 0.0002f;  // the counterpart: the dodge cap falls per stack, from SWORDSMAN_DODGE_MAX to 20% at the cap
// Archer: quick and deadly with its arrows, but fragile
constexpr float ARCHER_MAX_HEALTH        = 70.0f;
constexpr float ARCHER_SPEED             = 330.0f;
constexpr float ARCHER_DODGE             = 0.1f;
constexpr float ARCHER_DAMAGE            = 65.0f;
constexpr float ARCHER_ATTACK_INTERVAL   = 0.3f;
constexpr float ARCHER_REGEN             = 1.0f;   // health per second: 2 made her outlive the others by far (step 59)
constexpr float ARCHER_CRIT_CHANCE       = 0.1f;
constexpr float ARCHER_CRIT_DAMAGE       = 2.0f;   // instead of CRIT_DAMAGE: its critical arrows hit twice as hard
constexpr float ARCHER_ARMOR             = 0.0f;
constexpr float ARCHER_INVULN_TIME       = 0.5f;
// Added at each level up: the archer grows deadlier
constexpr float ARCHER_GROWTH_HEALTH     = 1.0f;
constexpr float ARCHER_GROWTH_ARMOR      = 0.0f;
constexpr float ARCHER_GROWTH_DAMAGE     = 2.0f;
constexpr float ARCHER_GROWTH_CRIT       = 0.003f;
constexpr float ARCHER_GROWTH_DODGE      = 0.005f; // she dodges more as she grows, capped by ARCHER_DODGE_MAX
constexpr float ARCHER_DODGE_MAX         = 0.75f;
constexpr float ARCHER_CRIT_CHANCE_MAX   = 0.9f;
constexpr float ARCHER_CRIT_DAMAGE_MAX   = 100.0f; // no cap
constexpr float ARCHER_SHOT_TIME         = 0.3f;  // seconds, the draw and release animation
constexpr float EXPLOSIVE_ARROW_DAMAGE   = 1.0f;  // ratio of the attack damage, passive of the archer
constexpr float EXPLOSIVE_ARROW_RADIUS   = 110.0f;
constexpr float ARCHER_PIERCE_PER_LEVEL  = 0.006f; // share of the enemy armor her hits ignore, per level; not the late damage reduction
constexpr float ARCHER_PIERCE_MAX        = 0.3f;   // reached at level 50: more than before (15% at level 15), but spread over the run
static_assert(ARCHER_PIERCE_MAX <= 1.0f, "armor cannot be pierced more than whole");
constexpr float ARCHER_CRIT_COOLDOWN     = 0.2f;  // seconds taken off her ability cooldowns by each critical arrow, passive of the archer
constexpr float EXPLOSION_TIME           = 0.5f;  // seconds, drawing only
// Wizard: a spell caster, its bolts mostly feed its mana
constexpr float WIZARD_MAX_HEALTH        = 90.0f;  // a caster stands its ground longer than the archer
constexpr float WIZARD_SPEED             = 330.0f;
constexpr float WIZARD_DODGE             = 0.1f;
constexpr float WIZARD_DAMAGE            = 100.0f; // scales its spells too
constexpr float WIZARD_ATTACK_INTERVAL   = 0.3f;
constexpr float WIZARD_REGEN             = 0.5f;   // health per second, low: the Arcane Ward defends the wizard instead
constexpr float WIZARD_MANA_HEAL         = 0.004f; // share of his max health healed per point of mana spent on spells
constexpr float WIZARD_CRIT_CHANCE       = 0.1f;
constexpr float WIZARD_ARMOR             = 0.0f;
constexpr float WIZARD_INVULN_TIME       = 0.5f;
// Added at each level up: the wizard grows deadlier
constexpr float WIZARD_GROWTH_HEALTH     = 1.0f;
constexpr float WIZARD_GROWTH_ARMOR      = 0.0f;
constexpr float WIZARD_GROWTH_DAMAGE     = 2.0f;
constexpr float WIZARD_GROWTH_CRIT       = 0.003f;
constexpr float WIZARD_GROWTH_DODGE      = 0.0f;
constexpr float WIZARD_DODGE_MAX         = 0.2f;
constexpr float WIZARD_CRIT_CHANCE_MAX   = 0.75f;
constexpr float WIZARD_CRIT_DAMAGE_MAX   = 2.5f;
constexpr float WIZARD_CAST_TIME       = 0.3f;  // seconds, the cast animation of a bolt
constexpr float ARCANE_MASTERY_SPELLS  = 2.0f;  // spell damage multiplier, passive of the wizard
constexpr float ARCANE_MASTERY_MANA    = 1.5f;  // mana given back by each bolt that hits
constexpr float ARCANE_RESONANCE_MANA   = 100.0f; // mana spent on spells for one stack of Resonance...
constexpr float ARCANE_RESONANCE_DAMAGE = 0.005f; // ...which adds this share to all the wizard's damage for the run. The spell that earns a stack crits on every hit.
constexpr float ARCANE_WARD_PER_HIT     = 0.01f; // shield per enemy a spell hits when cast, times the wizard's level. The wizard dies of slow wear: a little more made him near immortal in simulation
constexpr float ARCANE_WARD_MAX         = 0.1f;  // share of the max health the shield stops at
constexpr float ARCANE_WARD_TIME        = 5.0f;  // seconds before the unspent shield fades, renewed by each hit
// Knight: a tank, slow but tough. Slower than the fastest eyes: he stands and fights instead of fleeing.
constexpr float KNIGHT_MAX_HEALTH        = 160.0f;
constexpr float KNIGHT_SPEED             = 270.0f;
constexpr float KNIGHT_DODGE             = 0.0f;
constexpr float KNIGHT_DAMAGE            = 70.0f;
constexpr float KNIGHT_ATTACK_INTERVAL   = 0.4f;
constexpr float KNIGHT_REGEN             = 0.0f;
constexpr float KNIGHT_CRIT_CHANCE       = 0.03f;
constexpr float KNIGHT_ARMOR             = 0.2f;
constexpr float KNIGHT_INVULN_TIME       = 0.5f;
// Added at each level up: the knight grows tougher. The armor is half of his passive, Bastion.
constexpr float KNIGHT_GROWTH_HEALTH     = 6.0f;
constexpr float KNIGHT_GROWTH_ARMOR      = 0.01f;
constexpr float KNIGHT_GROWTH_DAMAGE     = 1.0f;
constexpr float KNIGHT_GROWTH_CRIT       = 0.0f;
constexpr float KNIGHT_GROWTH_DODGE      = 0.0f;
constexpr float KNIGHT_DODGE_MAX         = 0.0f; // he takes the hits
constexpr float KNIGHT_CRIT_CHANCE_MAX   = 0.6f;
constexpr float KNIGHT_CRIT_DAMAGE_MAX   = 2.25f;
// Bastion aura: hits every enemy that touches it, each AURA_TICK seconds. Size and damage grow with the max health.
constexpr float KNIGHT_AURA_TICK              = 0.5f;
constexpr float KNIGHT_AURA_RADIUS            = 80.0f;  // pixels, plus...
constexpr float KNIGHT_AURA_RADIUS_PER_HEALTH = 0.5f;   // ...this per point of max health
constexpr float KNIGHT_AURA_RADIUS_MAX        = 350.0f;
constexpr float KNIGHT_AURA_DAMAGE_PER_HEALTH = 0.05f;  // damage of each hit, per point of max health
constexpr float KNIGHT_AURA_HEAL              = 0.0045f; // share of the max health healed per second for each enemy in the aura...
constexpr int   KNIGHT_AURA_HEAL_ENEMIES      = 10;     // ...counting this many at most
static_assert(SWORDSMAN_MAX_HEALTH > 0.0f && WIZARD_MAX_HEALTH > 0.0f && ARCHER_MAX_HEALTH > 0.0f && KNIGHT_MAX_HEALTH > 0.0f, "every hero must start alive");
static_assert(BLINK_PERIOD > 0.0f && BLINK_PERIOD <= SWORDSMAN_INVULN_TIME && BLINK_PERIOD <= WIZARD_INVULN_TIME && BLINK_PERIOD <= ARCHER_INVULN_TIME && BLINK_PERIOD <= KNIGHT_INVULN_TIME, "the blink must fit in the invulnerability");
static_assert(KNIGHT_AURA_TICK > 0.0f && KNIGHT_AURA_RADIUS < KNIGHT_AURA_RADIUS_MAX, "invalid aura");

// Enemies
constexpr int   MAX_ENEMIES           = 200;
constexpr float ENEMY_SPEED_VARIATION = 0.3f;   // each enemy gets +/- this ratio
constexpr int   ENEMY_AIM_SPREAD      = 40;     // pixels around the player center, avoids a single stack
constexpr float ENEMY_GROUND_SPACING  = 0.8f;   // ground enemies keep this share of their two radii between them
constexpr float ENEMY_HEALTH_DOUBLING  = 110.0f; // seconds of run to double the health of new enemies
constexpr float ENEMY_DAMAGE_DOUBLING  = 240.0f; // same, for the contact damage
constexpr float ENEMY_HEALTH_VARIATION = 0.3f;  // +/- this ratio, so that any damage increase matters
constexpr float ENEMY_ARMOR_PER_MINUTE = 0.1f;  // share of the damage blocked by new enemies, per minute of run
constexpr float ENEMY_ARMOR_MAX        = 0.7f;  // reached at 7 min. Less let the life steal of the swordsman make runs endless
// Final damage reduction of new enemies, applied after the armor: none before START, then it closes half of the gap to MAX
// every HALF_TIME seconds. Late runs end even when the player damage explodes (a future armor penetration will not touch it).
constexpr float ENEMY_REDUCTION_START     = 300.0f;
constexpr float ENEMY_REDUCTION_HALF_TIME = 300.0f;
constexpr float ENEMY_REDUCTION_MAX       = 0.95f;
static_assert(ENEMY_REDUCTION_MAX >= 0.0f && ENEMY_REDUCTION_MAX < 1.0f && ENEMY_REDUCTION_HALF_TIME > 0.0f, "every hit must still deal damage");
constexpr float ENEMY_FLASH_TIME       = 0.12f;   // seconds in red after a hit
constexpr float ENEMY_HURT_TIME        = 0.25f;   // seconds of hit animation
constexpr float ENEMY_DEATH_TIME       = 0.7f;    // seconds of death animation, the body then disappears
constexpr float ENEMY_DESPAWN_DISTANCE = 1500.0f; // farther enemies are recycled

// Enemy types, at the start of a run: health and contact damage then double with time.
// UNLOCK: seconds of run before the type appears. WEIGHT: share of the spawns among the unlocked types.
constexpr float BAT_RADIUS        = 20.0f;
constexpr float BAT_HEALTH        = 50.0f;
constexpr float BAT_DAMAGE        = 10.0f;
constexpr float BAT_SPEED         = 140.0f;
constexpr int   BAT_XP            = 1;
constexpr int   BAT_WEIGHT        = 6;
constexpr float BAT_UNLOCK        = 0.0f;
// Flying eye: fast and fragile, still slower than every hero
constexpr float EYE_RADIUS        = 20.0f;
constexpr float EYE_HEALTH        = 25.0f;
constexpr float EYE_DAMAGE        = 7.0f;
constexpr float EYE_SPEED         = 220.0f;
constexpr int   EYE_XP            = 1;
constexpr int   EYE_WEIGHT        = 3;
constexpr float EYE_UNLOCK        = 60.0f;
// Skeleton: slow and tough, walks on the ground
constexpr float SKELETON_RADIUS   = 30.0f;
constexpr float SKELETON_HEALTH   = 150.0f;
constexpr float SKELETON_DAMAGE   = 12.0f;
constexpr float SKELETON_SPEED    = 70.0f;
constexpr int   SKELETON_XP       = 3;
constexpr int   SKELETON_WEIGHT   = 2;
constexpr float SKELETON_UNLOCK   = 120.0f;
// Mushroom: walks on the ground, keeps its distance and throws spores
constexpr float MUSHROOM_RADIUS   = 24.0f;
constexpr float MUSHROOM_HEALTH   = 75.0f;
constexpr float MUSHROOM_DAMAGE   = 6.0f;
constexpr float MUSHROOM_SPEED    = 100.0f;
constexpr int   MUSHROOM_XP       = 2;
constexpr int   MUSHROOM_WEIGHT   = 1;
constexpr float MUSHROOM_UNLOCK   = 180.0f;
constexpr float SHOOTER_RANGE_MIN   = 300.0f; // backs off when the player is closer
constexpr float SHOOTER_RANGE_MAX   = 450.0f; // walks closer when the player is farther
constexpr float SHOOTER_FIRE_RANGE  = 650.0f;
constexpr float SHOOTER_RELOAD    = 3.5f;    // seconds between two spores
constexpr float SHOOTER_WINDUP    = 0.5f;    // seconds of throw animation before the spore leaves, standing still
constexpr int   MAX_ENEMY_SHOTS   = 48;
constexpr float ENEMY_SHOT_SPEED  = 320.0f; // pixels per second, straight at where the player was
constexpr float ENEMY_SHOT_RADIUS = 9.0f;
constexpr float ENEMY_SHOT_LIFETIME = 3.0f;
// Summoner (evil wizard): walks on the ground, keeps its distance like the mushroom and calls bats around itself
constexpr float SUMMONER_RADIUS   = 28.0f;
constexpr float SUMMONER_HEALTH   = 120.0f;
constexpr float SUMMONER_DAMAGE   = 10.0f;  // contact only
constexpr float SUMMONER_SPEED    = 90.0f;
constexpr int   SUMMONER_XP       = 4;
constexpr int   SUMMONER_WEIGHT   = 1;
constexpr float SUMMONER_UNLOCK   = 240.0f;
constexpr float SUMMON_RELOAD     = 6.0f;   // seconds between two calls
constexpr float SUMMON_WINDUP     = 0.4f;   // seconds of cast animation before the bats appear, standing still
constexpr int   SUMMON_COUNT      = 3;      // bats per call
constexpr float SUMMON_SPREAD     = 60.0f;  // the bats appear up to this far around it
static_assert(SUMMON_WINDUP > 0.0f && SUMMON_WINDUP < SUMMON_RELOAD, "a summoner must call before its next reload");
// Elites (mini-bosses): a bigger copy of a monster of the moment, every ELITE_INTERVAL seconds
constexpr float ELITE_FIRST       = 90.0f;
constexpr float ELITE_INTERVAL    = 90.0f;
constexpr float ELITE_HEALTH      = 12.0f;  // multiplier of the monster health
constexpr float ELITE_DAMAGE      = 1.5f;   // multiplier of its damage
constexpr float ELITE_SIZE        = 1.5f;   // sprite and hitbox
constexpr int   ELITE_XP          = 10;
constexpr float ELITE_STAGGER     = 0.4f;   // share of the knockback it takes
// Boss: the goblin warlord, every BOSS_INTERVAL seconds, one at a time. Health and damage double with time like the others.
constexpr float BOSS_FIRST        = 300.0f;
constexpr float BOSS_INTERVAL     = 300.0f;
constexpr float BOSS_RADIUS       = 55.0f;  // hitbox 110 px tall: a jump clears it
constexpr float BOSS_HEALTH       = 2500.0f;
constexpr float BOSS_DAMAGE       = 20.0f;
constexpr float BOSS_SPEED        = 90.0f;
constexpr int   BOSS_XP           = 40;
constexpr float BOSS_STAGGER      = 0.1f;
// Charge: stops and flashes for WINDUP seconds, then rushes for TIME seconds toward where the player was
constexpr float BOSS_CHARGE_RELOAD = 6.0f;
constexpr float BOSS_CHARGE_WINDUP = 0.8f;
constexpr float BOSS_CHARGE_TIME   = 0.8f;
constexpr float BOSS_CHARGE_SPEED  = 700.0f;
constexpr float BOSS_CHARGE_RANGE  = 700.0f;
constexpr float BOSS_BANNER_TIME   = 3.0f;  // seconds the boss name stays on screen
constexpr float ENEMY_RADIUS_MAX  = BOSS_RADIUS;

static_assert(SKELETON_RADIUS * ELITE_SIZE <= ENEMY_RADIUS_MAX, "ENEMY_RADIUS_MAX must stay the biggest radius");
static_assert(BOSS_FIRST >= ELITE_FIRST && BOSS_CHARGE_WINDUP + BOSS_CHARGE_TIME < BOSS_CHARGE_RELOAD, "invalid boss timings");
static_assert(BOSS_CHARGE_SPEED > SWORDSMAN_SPEED && BOSS_CHARGE_SPEED > WIZARD_SPEED && BOSS_CHARGE_SPEED > ARCHER_SPEED && BOSS_CHARGE_SPEED > KNIGHT_SPEED, "the charge must be jumped over, not outrun");
static_assert(JUMP_SPEED * JUMP_SPEED / (2.0f * GRAVITY) > 2.0f * BOSS_RADIUS, "a jump must clear the boss");

// The music of the run changes with the first two bosses
constexpr float MUSIC_LEVEL2_TIME  = BOSS_FIRST;
constexpr float MUSIC_LEVEL3_TIME  = BOSS_FIRST + BOSS_INTERVAL;
static_assert(MUSIC_LEVEL2_TIME < MUSIC_LEVEL3_TIME, "the tracks follow each other");

// Chests: every elite and boss leaves one. Touching it offers a choice of items.
constexpr int   MAX_CHESTS        = 8;      // a chest that finds no slot is opened at once
constexpr float CHEST_SIZE        = 48.0f;  // pixels, width of the box
constexpr float BOMB_DAMAGE       = 10.0f;  // ratio of the attack damage, to every enemy on screen
constexpr float BOMB_FLASH_TIME   = 0.3f;   // seconds, drawing only
constexpr float SHIELD_COOLDOWN   = 20.0f;  // seconds between two blocked hits, divided by the shields owned
constexpr float ELIXIR_HEALTH     = 0.15f;  // share of the max health added, and healed, by each elixir
constexpr float WHETSTONE_DAMAGE  = 0.2f;   // damage added against elites and bosses by each whetstone
constexpr float HOURGLASS_COOLDOWN = 0.85f; // ability cooldown multiplier of each hourglass, down to COOLDOWN_MIN

static_assert(BAT_UNLOCK == 0.0f, "the first type must be there from the start");
static_assert(EYE_SPEED * (1.0f + ENEMY_SPEED_VARIATION) < SWORDSMAN_SPEED, "fleeing must stay possible");
static_assert(SHOOTER_RANGE_MIN < SHOOTER_RANGE_MAX && SHOOTER_RANGE_MAX < SHOOTER_FIRE_RANGE, "a shooter must fire from where it stops");
static_assert(SHOOTER_WINDUP > 0.0f && SHOOTER_WINDUP < SHOOTER_RELOAD, "a shooter must throw before its next reload");
static_assert(MAX_ENEMY_SHOTS * SHOOTER_RELOAD > ENEMY_SHOT_LIFETIME * 20.0f, "the shot pool can run out with 20 shooters");

// Spawner: enemies per second = START + GROWTH * time + ACCEL * time * time
constexpr float SPAWN_RATE_START  = 0.5f;
constexpr float SPAWN_RATE_GROWTH = 0.003f;   // added per second of run
constexpr float SPAWN_RATE_ACCEL  = 0.00002f; // keeps late runs dangerous as the player grows
constexpr float SPAWN_MARGIN      = 60.0f; // pixels outside the screen

static_assert(SPAWN_RATE_START > 0.0f && SPAWN_RATE_GROWTH >= 0.0f && SPAWN_RATE_ACCEL >= 0.0f, "invalid spawn rate");
static_assert(SPAWN_MARGIN > ENEMY_RADIUS_MAX, "enemies must appear off screen");
static_assert(ENEMY_SPEED_VARIATION >= 0.0f && ENEMY_SPEED_VARIATION < 1.0f, "every enemy must move forward");

// Combat
constexpr int   MAX_PROJECTILES     = 64;
constexpr int   MAX_GEMS            = 256;
constexpr int   MAX_BURSTS          = 16;
constexpr float ATTACK_RANGE        = 700.0f;
constexpr float ATTACK_INTERVAL_MIN = 0.1f;
constexpr float PROJECTILE_SPEED    = 700.0f;
constexpr float PROJECTILE_RADIUS   = 8.0f;
constexpr float ARROW_SCALE         = 3.0f;  // the arrow sprite is 24 x 5 px
constexpr float PROJECTILE_LIFETIME = 1.2f;
constexpr float MELEE_REACH         = 150.0f; // in front of the player center, matches the slash drawn in the sprite
constexpr float KNIGHT_MELEE_REACH  = 90.0f;  // his own: the sword of his first attack reaches 81 px in front of him
constexpr float MELEE_BACK          = 30.0f;  // behind the player center
constexpr float MELEE_TOP           = 90.0f;
constexpr float MELEE_BOTTOM        = 60.0f;
constexpr float MELEE_KNOCKBACK     = 600.0f; // pixels per second, fades out
constexpr float KNOCKBACK_DAMPING   = 8.0f;   // per second, the push covers about KNOCKBACK / DAMPING pixels
constexpr float MELEE_ANIM_TIME     = 0.2f;   // seconds, shortened when attacking faster
constexpr float GEM_RADIUS          = 10.0f;
constexpr float GEM_FALL_SPEED      = 300.0f;

static_assert(MAX_PROJECTILES * ATTACK_INTERVAL_MIN > PROJECTILE_LIFETIME, "the projectile pool can run out");
static_assert(SWORDSMAN_ATTACK_INTERVAL >= ATTACK_INTERVAL_MIN && WIZARD_ATTACK_INTERVAL >= ATTACK_INTERVAL_MIN && KNIGHT_ATTACK_INTERVAL >= ATTACK_INTERVAL_MIN, "invalid attack interval");

// Mana and abilities
constexpr float PLAYER_MAX_MANA     = 100.0f;
constexpr float PLAYER_MANA_REGEN   = 5.0f; // per second
constexpr int   ABILITY_SLOTS       = 3;
constexpr float ABILITY_BEAM_WIDTH  = 40.0f; // pixels, abilities shaped as a beam
constexpr float ENEMY_SLOW_FACTOR   = 0.4f;  // speed multiplier of a slowed enemy
constexpr int   ABILITY_LEVELS      = 10;   // an ability choice every this many levels
constexpr float ABILITY_LEVEL_BONUS = 0.4f; // damage added by each ability level, as a ratio

// Abilities that leave the hero: Wind Slash's tornado, Phantom Dance's clone
constexpr float ABILITY_THROW_TIME      = 0.3f;  // seconds the hero plays the throw, then attacks again
constexpr float ABILITY_FADE_TIME       = 0.25f; // seconds a lasting effect takes to fade out
constexpr float ABILITY_VFX_SCALE       = 1.6f;  // drawing size of the effects
constexpr float ABILITY_PROJECTILE_LIFT = 30.0f; // pixels the tornado is drawn above the hero's center, to stand on the ground
constexpr float CLONE_REACH             = 30.0f; // pixels: the clone stops at the first enemy this close
constexpr float GHOST_FRAME_TIME        = 0.07f; // seconds per frame of the clone
constexpr float CLONE_STRIKE_TIME       = 0.42f; // seconds per attack of the dancing clone

// Knight abilities
constexpr float TAUNT_PULL          = 0.8f;  // share of the distance to the knight the enemies hit are pulled
constexpr float TAUNT_WEAKEN_TIME   = 5.0f;  // seconds the enemies hit deal less damage...
constexpr float TAUNT_WEAKEN_FACTOR = 0.5f;  // ...this share of it
constexpr float RAMPART_BARRIER     = 0.3f;  // damage absorbed, as a share of the max health
constexpr float RAMPART_TIME        = 6.0f;  // seconds before the unspent barrier fades
constexpr float TIME_STOP_STUN      = 2.5f;  // seconds Time Stop freezes, times the share of the knockback the enemy takes
constexpr float BLADE_OFFSET        = 75.0f; // Blade Dance: pixels from the knight's center to each of his two blades
constexpr float RETRIBUTION_TIME    = 6.0f;  // seconds of Retribution, longer with each level as Eagle Eye
constexpr float RETRIBUTION_PER_HIT = 0.1f;  // damage added by each hit taken meanwhile, spells and aura included...
constexpr int   RETRIBUTION_MAX     = 10;    // ...this many hits at most: +100%
constexpr float THORNS_TIME         = 6.0f;  // seconds of thorns after a Taunt
constexpr float THORNS_DAMAGE       = 0.1f;  // each foe touching the knight takes this share of his effective health, every aura tick
constexpr float TAUNT_HEAL          = 0.015f; // share of the max health healed for each enemy pulled...
constexpr int   TAUNT_HEAL_ENEMIES  = 10;    // ...counting this many at most
constexpr float RAMPART_REFLECT     = 0.2f;  // damage of a spore sent back by the barrier, share of the knight's effective health
// Taunt's damage ratio applies to the effective health, max health / (1 - armor), instead of the attack damage
static_assert(TAUNT_PULL < 1.0f && TAUNT_WEAKEN_FACTOR < 1.0f, "a taunt pulls short of the knight and weakens");

// Archer abilities
constexpr float GRAVITY_PULL        = 0.35f; // share of the distance to the field's center the enemies in it are pulled, at each hit; they are weakened as by a taunt
constexpr float GRAVITY_FLIGHT_TIME = 0.15f; // seconds the arrow is drawn flying to the field
constexpr float FOCUS_TIME          = 5.0f;  // seconds Eagle Eye lasts at level 1, ABILITY_LEVEL_BONUS longer per level...
constexpr float FOCUS_ATTACK_SPEED  = 0.4f;  // ...adding this share of attack speed...
constexpr float FOCUS_CRIT_DAMAGE   = 0.5f;  // ...and this much crit damage (+50 points)
// Storm Arrow, the archer's: leaps from foe to foe, one hit per tick of its table row
constexpr int   STORM_LINKS         = 6;     // foes hit at level 1, the first included...
constexpr int   STORM_LINKS_PER_LEVEL = 1;   // ...plus this per ability level
constexpr int   STORM_LINKS_MAX     = 12;    // room kept for them
constexpr float STORM_BOLT_TIME     = 0.3f;  // seconds a leap stays drawn
// Arrow Rain shreds: the foes it hits lose part of their armor for a while
constexpr float SHRED_ARMOR         = 0.5f;  // share of the enemy armor removed
constexpr float SHRED_TIME          = 5.0f;  // seconds, renewed by each hit
static_assert(GRAVITY_PULL < 1.0f, "the field pulls toward its center, not past it");
// The archer's Wings: she rises straight up, then flies out of reach of the ground foes, each shot a volley
constexpr float GLIDE_TIME          = 3.5f;   // seconds of flight, the rise included
constexpr float GLIDE_HEIGHT        = 240.0f; // pixels above the ground she rises to
constexpr float GLIDE_LIFT_SPEED    = 700.0f; // pixels per second she rises
constexpr int   FLIGHT_TARGETS      = 3;      // foes each of her shots hits at once while she flies, one arrow each

// Wizard: Invisibility, untouchable, and the foes lose him
constexpr float INVISIBILITY_TIME   = 3.0f;   // seconds at level 1, ABILITY_LEVEL_BONUS longer per level

// Swordsman: Crimson Moon cuts a half circle on one side, then his life steal grows for a while
constexpr float BLOOD_MOON_TIME     = 5.0f;   // seconds at level 1, ABILITY_LEVEL_BONUS longer per level
constexpr float BLOOD_MOON_STEAL    = 2.0f;   // life steal multiplied by this meanwhile
// Swordsman: Counter Stance parries every hit for a while, each parry strikes back around him
constexpr float COUNTER_TIME        = 1.5f;   // seconds of the stance
// Knight: Earthbreaker raises spikes along the ground on one side, stunning the foes on it
constexpr float EARTHBREAKER_STUN   = 1.5f;   // seconds, times the share of the knockback the enemy takes
constexpr float EARTHBREAKER_HEIGHT = 120.0f; // pixels above and below his center the spikes reach

// Damage numbers
constexpr int   MAX_POPUPS        = 48;
constexpr float POPUP_LIFETIME    = 0.7f;  // seconds
constexpr float HEAL_NUMBER_TIME  = 1.0f;  // seconds the green life steal number stays after the last heal
constexpr int   HEAL_NUMBER_FONT  = 24;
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
constexpr float UPGRADE_COOLDOWN      = 0.88f; // ability cooldown multiplier
constexpr float COOLDOWN_MIN          = 0.4f;
constexpr float UPGRADE_MANA_REGEN    = 1.5f;  // mana per second
constexpr float UPGRADE_DAMAGE        = 10.0f;
constexpr float UPGRADE_ATTACK_FACTOR = 0.91f; // attack interval multiplier
constexpr float UPGRADE_SPEED         = 15.0f;
constexpr float UPGRADE_DODGE         = 0.2f; // chance to ignore a hit
static_assert(SWORDSMAN_DODGE_MAX - RAGE_DODGE_CAP * RAGE_MAX >= 0.0f, "the Rage cannot push the dodge cap below zero");
constexpr float UPGRADE_ARMOR         = 0.1f; // share of the damage blocked
constexpr float ARMOR_MAX             = 0.5f;
constexpr float UPGRADE_MAX_HEALTH    = 25.0f;
constexpr float UPGRADE_REGEN         = 0.4f;  // health per second
constexpr float UPGRADE_PICKUP_RADIUS = 50.0f;
constexpr float UPGRADE_XP_GAIN       = 0.3f;

static_assert(XP_BASE > 0 && XP_GROWTH >= 0, "a level must cost XP");

// Achievements: what each one asks. Set with the simulator (step 58): each one is out of reach of most runs.
constexpr int   ACH_VETERAN_TIME    = 600;   // seconds survived with a given hero
constexpr int   ACH_MASTER_TIME     = 900;   // seconds survived with a given hero
constexpr int   ACH_LAST_NIGHT_TIME = 1200;  // seconds survived with any hero
constexpr int   ACH_RUN_KILLS       = 2000;  // in one run
constexpr int   ACH_MASSACRE_KILLS  = 4000;  // in one run
constexpr int   ACH_TOTAL_KILLS     = 25000; // over every run
constexpr int   ACH_ALL_KILLS       = 100000; // over every run
constexpr int   ACH_WARLORDS        = 2;     // Goblin Warlords in one run
constexpr int   ACH_RUN_SUMMONERS   = 25;    // Evil Wizards in one run
constexpr int   ACH_SUMMONERS       = 1000;  // Evil Wizards, over every run
constexpr int   ACH_ELITES          = 100;   // over every run
constexpr int   ACH_RUN_ELITES      = 8;     // in one run
constexpr int   ACH_RESONANCE       = 50;    // stacks of the wizard's Resonance
constexpr int   ACH_FLIGHT_KILLS    = 1000;  // while the archer flies, over every run
constexpr int   ACH_LEVEL           = 50;
constexpr int   ACH_HIGH_LEVEL      = 100;
constexpr int   ACH_SPELL_LEVEL     = 5;     // one spell
constexpr int   ACH_ARCHMAGE_LEVEL  = 8;     // one spell
constexpr int   ACH_ARSENAL_LEVEL   = 3;     // every slot at once
constexpr int   ACH_CHESTS          = 50;    // opened, over every run
constexpr int   ACH_KEPT_ITEMS      = 3;     // Shields, or Whetstones, held at once
constexpr int   ACH_BIG_HIT         = 10000; // damage of one hit
constexpr int   ACH_UNTOUCHED_TIME  = 240;   // seconds from the start without losing health
constexpr int   ACH_PURIST_TIME     = 300;   // seconds from the start without casting a spell
constexpr int   ACH_ASCETIC_TIME    = 600;   // seconds from the start without opening a chest
constexpr float ACH_CLOSE_CALL      = 0.1f;  // share of the maximum health to fall under, before healing back to full
constexpr int   ACH_RUNS            = 100;   // finished, over every run
constexpr int   ACH_PLAY_MINUTES    = 600;   // survived, over every run
constexpr float ACH_BANNER_TIME     = 3.0f;  // seconds an unlock stays on screen
