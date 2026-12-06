#include "../include/ability.hpp"
#include "../include/ui.hpp"
#include "../include/audio.hpp"
#include "../include/vfx.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iterator>
#include "raymath.h"

// Where an ability hits
enum class AbilityShape {
    AROUND, // a circle around the player
    BEAM,   // a line from the player toward the enemy that lines up the most others, radius long
    TARGET, // a circle on the thickest crowd
    PROJECTILE, // a circle that leaves the player and travels along the ground toward the nearest enemy
    CLONE,  // a ghost of the player rushes to the nearest enemy, then hits around itself where it stops
    SELF,   // hits nothing: a buff of the hero
    CHAIN,  // an arrow that leaps to the nearest foe not hit yet, one per tick, radius the longest leap
    BLADES, // two blades hovering at the hero's sides, each hits a circle around itself
    CRESCENT, // a half circle on the side that holds the most foes
    FISSURE // a strip of ground on the side that holds the most foes, radius long
};

// What a hit does besides damage, knockback and slow
enum class AbilityEffect {
    NONE,
    TAUNT,   // pulls toward the knight, the enemies hit deal less damage for a while
    BARRIER, // the cast raises a barrier that absorbs damage
    RETRIBUTION, // the knight hits harder with each hit he takes, for a while
    TIME_STOP, // longer than a stun, and the enemy shots in reach vanish
    PULL,     // a field that pulls toward its center at each hit and weakens as a taunt
    FOCUS,    // Eagle Eye: faster attacks and harder crits for a while
    SHRED,    // Arrow Rain: the foes hit lose part of their armor for a while
    GLIDE,    // the archer's Wings: she rises straight up, flies, and each shot is a volley
    INVISIBLE, // the wizard is untouchable and the foes lose him, for a while
    BLOOD_MOON, // Crimson Moon: the swordsman's life steal grows for a while
    COUNTER,  // the swordsman parries every hit for a while, each parry strikes back around him
    QUAKE     // Earthbreaker: stuns the foes hit
};

// An ability hits its area once, or repeatedly while it lasts
struct Ability {
    const char*     name;
    const char*     description;
    unsigned        heroes;       // who can learn it, HeroBit values
    AbilityShape    shape;
    PlayerAnimState anim;
    Color           color;
    float           manaCost;
    float           cooldown;     // seconds
    float           duration;     // seconds
    float           tickInterval; // seconds between two hits
    float           radius;       // length of a beam
    float           damage;       // ratio of the attack damage
    float           knockback;
    float           slow;         // seconds at reduced speed for the enemies hit
    float           speed;        // a dash of the player, or the travel of a projectile or clone; 0: the player moves freely
    bool            invulnerable;
    AbilityEffect   effect;
    Vfx             vfx;          // drawn instead of the plain circle or line
};

static constexpr unsigned SWORDSMAN = HeroBit(Hero::SWORDSMAN);
static constexpr unsigned WIZARD = HeroBit(Hero::WIZARD);
static constexpr unsigned ARCHER = HeroBit(Hero::ARCHER);
static constexpr unsigned KNIGHT = HeroBit(Hero::KNIGHT);

// name, description, heroes, shape, animation, color, mana, cooldown, duration, tick, radius, damage, knockback, slow, speed, invulnerable, effect, vfx
static constexpr AbilityEffect NONE = AbilityEffect::NONE;
static constexpr Vfx NO_VFX = Vfx::NONE;
static constexpr Ability ABILITIES[] = {
    { "Wings",       "Flies, each shot hits 3 foes",      ARCHER,             AbilityShape::SELF,   PlayerAnimState::ATTACK1, SKYBLUE,                 35.0f, 15.0f, 0.30f, 1.00f, 90.0f,  0.0f, 0.0f,    0.0f, 0.0f,    true,  AbilityEffect::GLIDE, Vfx::ANGEL_FEATHERS },
    { "Wind Slash",  "A tornado through the crowd",       SWORDSMAN,          AbilityShape::PROJECTILE, PlayerAnimState::ATTACK2, Color{ 170, 220, 235, 255 }, 30.0f, 6.0f, 1.20f, 0.20f, 70.0f, 1.0f, 250.0f, 0.0f, 450.0f, false, NONE, Vfx::TORNADO },
    { "Phantom Dance", "A ghost blade dances on a foe",   SWORDSMAN,          AbilityShape::CLONE,  PlayerAnimState::ATTACK3, Color{ 140, 150, 255, 255 }, 40.0f, 9.0f,  1.60f, 0.15f, 130.0f, 0.6f, 100.0f,  0.0f, 1400.0f, false, NONE, Vfx::BLADE_DANCE },
    { "Iaido",       "One draw, one cut through the line", SWORDSMAN,         AbilityShape::BEAM,   PlayerAnimState::ATTACK1, Color{ 235, 235, 255, 255 }, 30.0f, 7.0f,  0.30f, 1.00f, 450.0f, 3.0f, 200.0f,  0.0f, 1000.0f, true,  NONE, Vfx::QUICKDRAW },
    { "Arcane Ray",  "A ray through every enemy in line", WIZARD,             AbilityShape::BEAM,   PlayerAnimState::ATTACK3, Color{ 230, 90, 255, 255 },  30.0f, 6.0f,  0.60f, 0.20f, 700.0f, 1.2f, 150.0f,  0.0f, 0.0f,    false, NONE, Vfx::ARCANE_BEAM },
    { "Fire Rain",   "Burns the thickest crowd",          WIZARD,             AbilityShape::TARGET, PlayerAnimState::ATTACK2, Color{ 255, 100, 40, 255 },  40.0f, 9.0f,  1.50f, 0.30f, 150.0f, 0.9f, 0.0f,    0.0f, 0.0f,    false, NONE, Vfx::METEOR },
    { "Frost Nova",  "Pushes back and slows all around",  WIZARD,             AbilityShape::AROUND, PlayerAnimState::LANDING, Color{ 140, 200, 255, 255 }, 30.0f, 10.0f, 0.40f, 1.00f, 280.0f, 0.6f, 900.0f,  3.0f, 0.0f,    false, NONE, Vfx::FROST_NOVA },
    { "Gravity Arrow", "A field that pulls foes in",        ARCHER,             AbilityShape::TARGET, PlayerAnimState::ATTACK2, Color{ 180, 110, 255, 255 }, 25.0f, 10.0f, 2.50f, 0.25f, 170.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::PULL, Vfx::GRAVITY_WELL },
    { "Arrow Rain",  "Arrows over the thickest crowd",    ARCHER,             AbilityShape::TARGET, PlayerAnimState::ATTACK3, Color{ 235, 200, 120, 255 }, 32.0f, 9.0f,  1.50f, 0.25f, 170.0f, 0.8f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::SHRED, Vfx::ARROW },
    { "Blade Dance", "Two blades strike at his sides",    KNIGHT,             AbilityShape::BLADES, PlayerAnimState::ATTACK2, Color{ 200, 215, 255, 255 }, 30.0f, 12.0f, 4.00f, 0.40f, 75.0f,  0.12f, 150.0f, 0.0f, 0.0f,    false, NONE, Vfx::BLADE_DANCE },
    { "Taunt",       "Pulls, weakens, heals; thorns",     KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK2, Color{ 230, 70, 60, 255 },   30.0f, 12.0f, 0.40f, 1.00f, 420.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::TAUNT, Vfx::ROAR },
    { "Rampart",     "A barrier that absorbs damage",     KNIGHT,             AbilityShape::AROUND, PlayerAnimState::ATTACK3, Color{ 255, 210, 90, 255 },  30.0f, 14.0f, 0.30f, 1.00f, 150.0f, 0.5f, 500.0f,  0.0f, 0.0f,    false, AbilityEffect::BARRIER, Vfx::GROUND_SLAM },
    { "Retribution", "Each hit taken adds damage",        KNIGHT,             AbilityShape::SELF,   PlayerAnimState::ATTACK1, Color{ 230, 60, 40, 255 },   25.0f, 14.0f, 0.30f, 1.00f, 90.0f,  0.0f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::RETRIBUTION, Vfx::BLOOD_NOVA },
    { "Time Stop",   "Freezes foes and shots around",     WIZARD,             AbilityShape::AROUND, PlayerAnimState::ATTACK1, Color{ 245, 215, 120, 255 }, 35.0f, 14.0f, 0.40f, 1.00f, 320.0f, 0.3f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::TIME_STOP, Vfx::TIME_STOP },
    { "Eagle Eye",   "Shoots faster, crits harder",       ARCHER,             AbilityShape::SELF,   PlayerAnimState::ATTACK1, Color{ 255, 200, 80, 255 },  25.0f, 14.0f, 0.30f, 1.00f, 90.0f,  0.0f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::FOCUS, NO_VFX },
    { "Storm Arrow", "Leaps from foe to foe",             ARCHER,             AbilityShape::CHAIN,  PlayerAnimState::ATTACK2, Color{ 150, 210, 255, 255 }, 25.0f, 7.0f,  1.00f, 0.08f, 300.0f, 1.0f, 0.0f,    0.0f, 0.0f,    false, NONE, Vfx::LIGHTNING_IMPACT },
    { "Invisibility", "Vanishes, untouchable",            WIZARD,             AbilityShape::SELF,   PlayerAnimState::ATTACK1, Color{ 190, 120, 255, 255 }, 50.0f, 30.0f, 0.30f, 1.00f, 90.0f,  0.0f, 0.0f,    0.0f, 0.0f,    false, AbilityEffect::INVISIBLE, Vfx::BLINK_OUT },
    { "Crimson Moon", "A red cut, then more life steal",  SWORDSMAN,          AbilityShape::CRESCENT, PlayerAnimState::ATTACK2, Color{ 220, 40, 60, 255 }, 35.0f, 10.0f, 0.40f, 1.00f, 260.0f, 2.5f, 350.0f, 0.0f, 0.0f,    false, AbilityEffect::BLOOD_MOON, Vfx::SCYTHE_REAP },
    { "Counter Stance", "Parries hits, strikes back",    SWORDSMAN,          AbilityShape::SELF,   PlayerAnimState::ATTACK1, Color{ 210, 225, 255, 255 }, 25.0f, 12.0f, 0.30f, 1.00f, 180.0f, 1.5f, 300.0f,  0.0f, 0.0f,    false, AbilityEffect::COUNTER, Vfx::PARRY },
    { "Earthbreaker", "Spikes stun along the ground",    KNIGHT,             AbilityShape::FISSURE, PlayerAnimState::ATTACK3, Color{ 170, 130, 90, 255 }, 30.0f, 12.0f, 0.50f, 1.00f, 450.0f, 0.25f, 0.0f,  0.0f, 0.0f,    false, AbilityEffect::QUAKE, Vfx::EARTH_SPIKE },
};
static const int ABILITY_COUNT = (int)std::size(ABILITIES);
static const int ARCANE_RAY = 4;
static_assert(ABILITIES[ARCANE_RAY].heroes == WIZARD && ABILITIES[ARCANE_RAY].shape == AbilityShape::BEAM, "ARCANE_RAY must point to the wizard's ray");
// In the order of ABILITIES. RPG Ability Icons Collection by frosty_rabbid, CC0, 24x24 pixels
static const char* ICON_PATHS[] = { "dash", "wind-slash", "phantom-dance", "iaido", "arcane-ray", "fire-rain", "frost-nova",
                                    "gravity-arrow", "arrow-rain", "blade-dance", "taunt", "rampart", "retribution", "time-stop", "eagle-eye", "storm-arrow", "invisibility",
                                    "crimson-moon", "counter-stance", "earthbreaker" };
static_assert(std::size(ICON_PATHS) == std::size(ABILITIES), "one icon per ability");
static Texture2D abilityIcons[ABILITY_COUNT] = {}; // empty until AbilityIconsLoad, as in the simulator
// Blade Dance's sword: Idylwild's Arsenal, CC0, 32x32 pixels, tip to the top right
static Texture2D swordTexture = {};
static const Vector2 SWORD_GUARD = { 10.5f, 20.5f }; // its guard, in its pixels
// The archer's wing, flying with Wings: White wing by twiswist, CC0, the large one of the top left 32x32 cell, root at the bottom left
static Texture2D wingTexture = {};
static const Vector2 WING_ROOT = { 3.0f, 28.0f };

static constexpr int CountAbilities(unsigned hero)
{
    int count = 0;
    for (const Ability& ability : ABILITIES) count += (ability.heroes & hero) != 0;
    return count;
}
static_assert(CountAbilities(SWORDSMAN) >= UPGRADE_CHOICES && CountAbilities(WIZARD) >= UPGRADE_CHOICES && CountAbilities(ARCHER) >= UPGRADE_CHOICES && CountAbilities(KNIGHT) >= UPGRADE_CHOICES,
              "not enough abilities to choose from");

// Physical keys: A, Z and E on an AZERTY keyboard
static const int  SLOT_KEYS[ABILITY_SLOTS]   = { KEY_Q, KEY_W, KEY_E };
static const char* SLOT_LABELS[ABILITY_SLOTS] = { "A", "Z", "E" };

void AbilityIconsLoad()
{
    for (int i = 0; i < ABILITY_COUNT; i++) abilityIcons[i] = LoadIcon(ICON_PATHS[i]);
    swordTexture = LoadTexture("assets/sprite-sheets/sword.png");
    wingTexture = LoadTexture("assets/sprite-sheets/wing.png");
}

void AbilityIconsUnload()
{
    for (Texture2D& icon : abilityIcons) UnloadTexture(icon);
    UnloadTexture(swordTexture);
    UnloadTexture(wingTexture);
}

// scale: whole pixels per icon pixel, to keep the pixel art sharp. Greyed out when it cannot be cast
static void DrawAbilityIcon(int ability, Vector2 center, int scale, bool enabled)
{
    DrawPixelIcon(abilityIcons[ability], center, scale, enabled ? WHITE : GRAY);
}

static Vector2 Center(const Player& player)
{
    Rectangle hitbox = player.getHitbox();
    return { hitbox.x + hitbox.width / 2.0f, hitbox.y + hitbox.height / 2.0f };
}

bool HasAbility(const Abilities& abilities)
{
    return std::any_of(std::begin(abilities.slots), std::end(abilities.slots), [](const AbilitySlot& s) { return s.ability != NO_ABILITY; });
}

static Vector2 BeamEnd(Vector2 origin, Vector2 target, float length)
{
    return Vector2Add(origin, Vector2Scale(Vector2Normalize(Vector2Subtract(target, origin)), length));
}

static Vector2 BeamEnd(const AbilityCast& cast, const Ability& ability)
{
    return BeamEnd(cast.origin, cast.target, ability.radius);
}

static bool InArea(const AbilityCast& cast, const Ability& ability, Vector2 playerCenter, Vector2 position, float radius);

// The enemy in reach where the ability hits the most: a line toward it, or a zone on it. Ties go to the nearest.
// A held arrow keeps the aim on its side. Without an enemy, a point ahead of the player.
static Vector2 AimPoint(const EnemyPool& enemies, const Ability& ability, Vector2 origin, bool left, bool sideHeld)
{
    Vector2 aim = { origin.x + (left ? -300.0f : 300.0f), origin.y };
    int most = 0;
    float nearest = ATTACK_RANGE;

    for (const Enemy& candidate : enemies.enemies) {
        float distance = Vector2Distance(origin, candidate.position);
        if (!candidate.active || distance >= ATTACK_RANGE) continue;
        if (sideHeld && (candidate.position.x < origin.x) != left) continue;

        int count = 0; // other shapes only need a direction: the nearest wins
        if (ability.shape == AbilityShape::BEAM || ability.shape == AbilityShape::TARGET || ability.shape == AbilityShape::CRESCENT || ability.shape == AbilityShape::FISSURE) {
            AbilityCast aimed;
            aimed.origin = origin;
            aimed.target = candidate.position;
            for (const Enemy& other : enemies.enemies) count += other.active && InArea(aimed, ability, origin, other.position, other.radius);
        }
        if (count > most || (count == most && distance < nearest)) {
            most = count;
            nearest = distance;
            aim = candidate.position;
        }
    }
    return aim;
}

static float Side(const AbilityCast& cast) { return cast.target.x < cast.origin.x ? -1.0f : 1.0f; }

static bool InArea(const AbilityCast& cast, const Ability& ability, Vector2 playerCenter, Vector2 position, float radius)
{
    const float ahead = (position.x - cast.origin.x) * Side(cast); // toward the target, from where it was cast
    switch (ability.shape) {
        case AbilityShape::CRESCENT: return ahead >= -radius && CheckCollisionCircles(cast.origin, ability.radius, position, radius);
        case AbilityShape::FISSURE:  return ahead >= -radius && ahead <= ability.radius + radius && fabsf(position.y - cast.origin.y) <= EARTHBREAKER_HEIGHT + radius;
        case AbilityShape::BEAM:   return CheckCollisionCircleLine(position, radius + ABILITY_BEAM_WIDTH / 2.0f, cast.origin, BeamEnd(cast, ability));
        case AbilityShape::TARGET: return CheckCollisionCircles(cast.target, ability.radius, position, radius);
        case AbilityShape::PROJECTILE:
        case AbilityShape::CLONE:  return CheckCollisionCircles(cast.effect, ability.radius, position, radius);
        case AbilityShape::SELF:
        case AbilityShape::CHAIN:  return false; // one foe at a time, picked by NextLink
        case AbilityShape::BLADES: return CheckCollisionCircles({ playerCenter.x - BLADE_OFFSET, playerCenter.y }, ability.radius, position, radius)
                                       || CheckCollisionCircles({ playerCenter.x + BLADE_OFFSET, playerCenter.y }, ability.radius, position, radius);
        case AbilityShape::AROUND: break;
    }
    return CheckCollisionCircles(playerCenter, ability.radius, position, radius);
}

static const Color CLONE_TINT = { 190, 210, 255, 255 };

// The knight's blades, Taunt and Earthbreaker hit as hard as he holds: on his toughness, not his attack
static bool OnToughness(const Ability& ability) { return ability.effect == AbilityEffect::TAUNT || ability.shape == AbilityShape::BLADES || ability.shape == AbilityShape::FISSURE; }

// A tornado, a clone or a gravity field goes on alone: the hero only throws it
static bool Leaves(const Ability& ability) { return ability.shape == AbilityShape::PROJECTILE || ability.shape == AbilityShape::CLONE || ability.shape == AbilityShape::CHAIN || ability.shape == AbilityShape::BLADES || ability.effect == AbilityEffect::PULL; }

bool AbilityHoldsAttack(const Abilities& abilities)
{
    return std::any_of(std::begin(abilities.casts), std::end(abilities.casts), [](const AbilityCast& cast) {
        if (cast.casting == NO_ABILITY) return false;
        const Ability& ability = ABILITIES[cast.casting];
        return !Leaves(ability) || ability.duration - cast.castTimer < ABILITY_THROW_TIME;
    });
}

static void StartCast(AbilityCast& cast, AbilitySlot& slot, Player& player, const EnemyPool& enemies)
{
    const Ability& ability = ABILITIES[slot.ability];

    int resonance = player.getResonance();
    player.SpendMana(ability.manaCost);
    cast.overloaded = player.getCharacter().passive == Passive::ARCANE_MASTERY && player.getResonance() > resonance;
    slot.cooldown = ability.cooldown * player.getStats().abilityCooldown;

    cast.casting = slot.ability;
    cast.shown = slot.ability;
    cast.shownTime = 0.0f;
    cast.castingLevel = slot.level;
    cast.castTimer = ability.duration;
    cast.tickTimer = 0.0f;

    // The held arrow wins over the facing, which an attack animation may have turned toward its target
    bool left = player.isFacingLeft();
    bool sideHeld = IsKeyDown(KEY_LEFT) != IsKeyDown(KEY_RIGHT);
    if (sideHeld) left = IsKeyDown(KEY_LEFT);

    cast.origin = Center(player);
    cast.target = AimPoint(enemies, ability, cast.origin, left, sideHeld);
    if (ability.shape != AbilityShape::AROUND && ability.shape != AbilityShape::SELF) left = cast.target.x < cast.origin.x; // aimed spells face their target
    cast.effect = cast.origin;
    cast.arrival = -1.0f;
    cast.links = 0;

    PlaySfx(Sfx::SPELL);
    player.PlayAction(ability.anim, left, Leaves(ability) ? std::min(ability.duration, ABILITY_THROW_TIME) : ability.duration);
    if (ability.speed > 0.0f && !Leaves(ability)) player.Dash(ability.speed, ability.duration);
    if (ability.invulnerable) player.MakeInvulnerable(ability.duration);
    if (ability.effect == AbilityEffect::BARRIER) player.RaiseBarrier(RAMPART_BARRIER * player.getStats().maxHealth, RAMPART_TIME);
    if (ability.effect == AbilityEffect::TAUNT) player.StartThorns(THORNS_TIME);
    if (ability.effect == AbilityEffect::RETRIBUTION) player.StartRetribution(RETRIBUTION_TIME * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1)));
    if (ability.effect == AbilityEffect::FOCUS) player.StartFocus(FOCUS_TIME * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1))); // a level lasts longer, as others hit harder
    if (ability.effect == AbilityEffect::INVISIBLE) player.StartInvisibility(INVISIBILITY_TIME * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1)));
    if (ability.effect == AbilityEffect::GLIDE) player.StartGlide(GLIDE_TIME * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1)));
    if (ability.effect == AbilityEffect::BLOOD_MOON) player.StartBloodMoon(BLOOD_MOON_TIME * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1)));
    if (ability.effect == AbilityEffect::COUNTER) player.StartCounter(COUNTER_TIME);
}

// Storm Arrow: the nearest foe on screen not hit yet, in reach of the last one (of the archer for the first)
static Enemy* NextLink(AbilityCast& cast, const Ability& ability, EnemyPool& enemies, Vector2 playerCenter)
{
    if (cast.links >= std::min(STORM_LINKS_MAX, STORM_LINKS + STORM_LINKS_PER_LEVEL * (cast.castingLevel - 1))) return nullptr;
    const Vector2 from = cast.links > 0 ? cast.linkPoints[cast.links - 1] : playerCenter;
    float nearest = cast.links > 0 ? ability.radius : ATTACK_RANGE;
    int best = -1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        const Enemy& enemy = enemies.enemies[i];
        bool onScreen = fabsf(enemy.position.x - playerCenter.x) <= GetScreenWidth() / 2.0f && enemy.position.y >= 0.0f && enemy.position.y <= GetScreenHeight();
        if (!enemy.active || !onScreen || std::find(cast.linked, cast.linked + cast.links, i) != cast.linked + cast.links) continue;
        float distance = Vector2Distance(from, enemy.position);
        if (distance < nearest) { nearest = distance; best = i; }
    }
    if (best < 0) return nullptr;
    cast.linked[cast.links] = best;
    cast.linkPoints[cast.links++] = enemies.enemies[best].position;
    return &enemies.enemies[best];
}

static void UpdateCast(AbilityCast& cast, Combat& combat, EnemyPool& enemies, Player& player, float dt)
{
    cast.shownTime += dt;
    if (cast.casting == NO_ABILITY) return;

    const Ability& ability = ABILITIES[cast.casting];
    const float elapsed = ability.duration - cast.castTimer;

    if (ability.shape == AbilityShape::PROJECTILE) { // along the ground, toward the side of the target
        float direction = cast.target.x < cast.origin.x ? -1.0f : 1.0f;
        cast.effect.x = cast.origin.x + direction * ability.speed * elapsed;
    }
    if (ability.shape == AbilityShape::CLONE && cast.arrival < 0.0f) { // rushes until it reaches its target or touches an enemy
        cast.effect = Vector2MoveTowards(cast.effect, cast.target, ability.speed * dt);
        bool contact = Vector2Equals(cast.effect, cast.target) != 0;
        for (const Enemy& enemy : enemies.enemies) {
            if (enemy.active && CheckCollisionCircles(cast.effect, CLONE_REACH, enemy.position, enemy.radius)) contact = true;
        }
        if (contact) cast.arrival = elapsed;
    }
    const bool hits = ability.shape != AbilityShape::CLONE || cast.arrival >= 0.0f; // the clone only strikes once there

    if (hits && cast.tickTimer <= 0.0f) {
        cast.tickTimer += ability.tickInterval;

        Vector2 playerCenter = Center(player);
        Vector2 center = ability.shape == AbilityShape::TARGET ? cast.target : Leaves(ability) ? cast.effect : playerCenter; // pushed away from it
        const Stats stats = player.getStats();
        float base = OnToughness(ability) ? EffectiveHealth(stats) : stats.attackDamage;
        float damage = base * ability.damage * (1.0f + ABILITY_LEVEL_BONUS * (cast.castingLevel - 1));
        if (player.getCharacter().passive == Passive::ARCANE_MASTERY) damage *= ARCANE_MASTERY_SPELLS;
        int pulled = 0, hit = 0;
        const Enemy* link = ability.shape == AbilityShape::CHAIN ? NextLink(cast, ability, enemies, playerCenter) : nullptr;
        if (ability.shape == AbilityShape::CHAIN && !link) cast.castTimer = 0.0f; // nobody left in reach: the arrow falls

        for (Enemy& enemy : enemies.enemies) {
            if (!enemy.active || (link ? &enemy != link : !InArea(cast, ability, playerCenter, enemy.position, enemy.radius))) continue;

            enemy.knockback = (enemy.position.x < center.x ? -ability.knockback : ability.knockback) * enemy.stagger;
            enemy.slow = std::max(enemy.slow, ability.slow);
            if (ability.effect == AbilityEffect::TAUNT) { // a push that covers most of the gap: about speed / damping pixels
                enemy.knockback = (center.x - enemy.position.x) * TAUNT_PULL * KNOCKBACK_DAMPING * enemy.stagger;
                enemy.weaken = TAUNT_WEAKEN_TIME;
                pulled++;
            }
            if (ability.effect == AbilityEffect::PULL) { // a little at each hit: the field gathers the crowd on its center
                enemy.knockback = (center.x - enemy.position.x) * GRAVITY_PULL * KNOCKBACK_DAMPING * enemy.stagger;
                enemy.weaken = TAUNT_WEAKEN_TIME;
            }
            if (ability.effect == AbilityEffect::SHRED) enemy.shred = SHRED_TIME; // before the hit, which already lands through the torn armor
            if (ability.effect == AbilityEffect::TIME_STOP) enemy.stun = std::max(enemy.stun, TIME_STOP_STUN * enemy.stagger);
            if (ability.effect == AbilityEffect::QUAKE) enemy.stun = std::max(enemy.stun, EARTHBREAKER_STUN * enemy.stagger);
            DamageEnemy(combat, player, enemy, damage, cast.overloaded);
            hit++;
        }
        player.HealShown(std::min(pulled, TAUNT_HEAL_ENEMIES) * TAUNT_HEAL * stats.maxHealth, HealSource::TAUNT);
        if (ability.effect == AbilityEffect::TIME_STOP) {
            for (EnemyShot& shot : enemies.shots)
                if (shot.active && InArea(cast, ability, playerCenter, shot.position, ENEMY_SHOT_RADIUS)) shot.active = false;
        }
        // Arcane Ward: the more a spell hits on its first tick, the thicker. Each tick would refill it endlessly.
        if (player.getCharacter().passive == Passive::ARCANE_MASTERY && hit > 0 && elapsed <= 0.0f)
            player.AddBarrier(hit * ARCANE_WARD_PER_HIT * player.getLevel(), ARCANE_WARD_MAX * stats.maxHealth, ARCANE_WARD_TIME);
    }

    if (hits) cast.tickTimer -= dt;
    cast.castTimer -= dt;
    if (cast.castTimer <= 0.0f) cast.casting = NO_ABILITY;
}

// Counter Stance: a parried hit strikes back the foes around him, and plays the parry again
static void Riposte(AbilityCast& cast, const AbilitySlot& slot, Combat& combat, EnemyPool& enemies, Player& player)
{
    const Ability& ability = ABILITIES[slot.ability];
    if (ability.effect != AbilityEffect::COUNTER || player.TakeCounters() == 0) return; // one parry at most per frame: each starts the invulnerability
    const Vector2 center = Center(player);
    const float damage = player.getStats().attackDamage * ability.damage * (1.0f + ABILITY_LEVEL_BONUS * (slot.level - 1));
    for (Enemy& enemy : enemies.enemies) {
        if (!enemy.active || !CheckCollisionCircles(center, ability.radius, enemy.position, enemy.radius)) continue;
        enemy.knockback = (enemy.position.x < center.x ? -ability.knockback : ability.knockback) * enemy.stagger;
        DamageEnemy(combat, player, enemy, damage, false);
    }
    cast.shown = slot.ability;
    cast.shownTime = 0.0f;
}

void AbilitiesUpdate(Abilities& abilities, Combat& combat, EnemyPool& enemies, Player& player, float dt)
{
    abilities.time += dt;
    const float refund = player.TakeCooldownRefund(); // the archer's critical arrows

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        AbilitySlot& slot = abilities.slots[i];
        AbilityCast& cast = abilities.casts[i];
        slot.cooldown = std::max(0.0f, slot.cooldown - dt - refund);

        bool ready = slot.ability != NO_ABILITY && slot.cooldown <= 0.0f && cast.casting == NO_ABILITY;
        if (ready && IsKeyPressed(SLOT_KEYS[i]) && player.getStats().currentMana >= ABILITIES[slot.ability].manaCost) StartCast(cast, slot, player, enemies);
        UpdateCast(cast, combat, enemies, player, dt);
        if (slot.ability != NO_ABILITY) Riposte(cast, slot, combat, enemies, player);
    }
}

// Drawing of the effects, in pixels and seconds
static const float ABILITY_VFX_MAX_SCALE = 4.0f;  // an effect around the hero grows with the radius, up to this
static const float ARROW_VFX_SCALE       = 2.5f;
static const float METEOR_DELAY          = 0.25f; // between two meteors
static const float METEOR_SPEEDUP        = 1.5f;  // a meteor plays faster than its sheet, to fit three in the rain
static const int   RAIN_ARROWS           = 7;
static const float RAIN_FALL_TIME        = 0.35f;
static const float RAIN_HEIGHT           = 300.0f;
static const float GRAVITY_WELL_VISIBLE  = 78.0f;  // pixels: the vortex's arms in its frame, scaled to fill the field
static const float GRAVITY_OPEN_TIME     = 0.25f; // seconds the vortex takes to open after the arrow lands
static const float FOCUS_AURA_SCALE      = 2.5f;
static const float RAGE_AURA_SCALE       = 2.2f;
static const float BLADE_SLASH_SCALE     = 1.2f;
static const float SWORD_SCALE           = 2.0f; // screen pixels per pixel of the sword sprite
static const float RAGE_AURA_GROWTH      = 0.12f; // per hit taken
static const Color RAGE_AURA_TINT        = { 255, 110, 90, 255 };
static const Color RAGE_PIP              = { 255, 70, 50, 255 };
static const float RAGE_PIP_STEP         = 15.0f; // pixels between two marks of Retribution above the knight
static const int   THORN_SPIKES          = 18;    // around the knight, feet left bare
static const float THORN_LENGTH          = 26.0f; // pixels, every other spike shorter
static const float THORN_WIDTH           = 9.0f;  // half the base
static const float THORN_GROW_TIME       = 0.2f;  // seconds to come out, and to go back in at the end
static const Color THORN_LIGHT           = { 205, 212, 225, 255 }; // the lit face of a spike
static const Color THORN_DARK            = { 70, 76, 92, 255 };
static const Color THORN_SHELL           = { 40, 44, 58, 255 };
static const float SCYTHE_SCALE          = 4.5f;  // Crimson Moon's cut, from a small sheet
static const Color BLOOD_TINT            = { 255, 70, 80, 255 }; // turns the violet cut red
static const int   SPIKE_CLUSTERS        = 3;     // Earthbreaker's spikes along its line, one after the other
static const float SPIKE_SCALE           = 1.5f;
static const float SPIKE_DELAY           = 0.08f; // seconds between two clusters
static const Color STANCE_STEEL          = { 210, 225, 255, 255 };
static const float WING_SCALE            = 3.0f;  // screen pixels per pixel of the wing sprite
static const float WING_FLAP_SPEED       = 14.0f; // radians per second of the beat
static const float WING_FLAP_ANGLE       = 25.0f; // degrees up and down
static const Color WING_FAR_TINT         = { 170, 175, 200, 255 }; // the wing behind her body, in its shadow

// One wing on the archer's back, turned around its root. back: -1 when it spreads to the left of the screen
static void DrawWing(Vector2 root, float back, float angle, Color tint)
{
    const float size = 32.0f * WING_SCALE;
    const Vector2 pivot = { (back < 0.0f ? 32.0f - WING_ROOT.x : WING_ROOT.x) * WING_SCALE, WING_ROOT.y * WING_SCALE };
    DrawTexturePro(wingTexture, { 0.0f, 0.0f, back < 0.0f ? -32.0f : 32.0f, 32.0f }, { root.x, root.y, size, size }, pivot, back * angle, tint); // a negative width mirrors it
}

// The Taunt's thorns: a shell of steel spikes around the knight's body. They spring out, breathe while they last, then sink back.
static void DrawThornShell(const Player& player, float time)
{
    const Rectangle box = player.getHitbox();
    const Vector2 center = Center(player);
    const float left = player.getThorns(), elapsed = THORNS_TIME - left;
    const float out = std::min({ 1.0f, elapsed / THORN_GROW_TIME, left / THORN_GROW_TIME });
    const float grow = (1.0f - (1.0f - out) * (1.0f - out)) * (1.0f + 0.06f * sinf(time * 6.0f)); // eased out, then breathing
    const float rx = box.width * 0.75f, ry = box.height * 0.6f;

    DrawEllipse((int)center.x, (int)center.y, rx, ry, Fade(THORN_SHELL, 0.35f * out));
    DrawEllipseLines((int)center.x, (int)center.y, rx, ry, Fade(THORN_LIGHT, 0.5f * out));
    for (int i = 0; i < THORN_SPIKES; i++) {
        float angle = i * 2.0f * PI / THORN_SPIKES;
        if (fabsf(angle - PI / 2.0f) < 0.5f) continue; // none into the ground
        Vector2 base = { center.x + cosf(angle) * rx, center.y + sinf(angle) * ry };
        Vector2 normal = Vector2Normalize({ cosf(angle) / rx, sinf(angle) / ry });
        Vector2 side = { -normal.y * THORN_WIDTH, normal.x * THORN_WIDTH };
        Vector2 tip = Vector2Add(base, Vector2Scale(normal, THORN_LENGTH * (i % 2 == 0 ? 1.0f : 0.7f) * grow));
        // Two faces, lit and dark, each counter-clockwise on screen or raylib does not fill it
        DrawTriangle(tip, Vector2Subtract(base, side), base, Fade(THORN_LIGHT, out));
        DrawTriangle(tip, base, Vector2Add(base, side), Fade(THORN_DARK, out));
    }
}

void AbilitiesDrawBehind(const Abilities& abilities, const Player& player)
{
    const Rectangle box = player.getHitbox();
    const Vector2 center = Center(player);
    if (player.isGliding()) { // Wings: two wings beat on the archer's back, the far one darker and a little ahead in the beat
        const float back = player.isFacingLeft() ? 1.0f : -1.0f;
        const Vector2 root = { center.x + back * 6.0f, box.y + box.height * 0.35f };
        const float beat = sinf(abilities.time * WING_FLAP_SPEED);
        DrawWing({ root.x - back * 8.0f, root.y }, back, WING_FLAP_ANGLE * sinf(abilities.time * WING_FLAP_SPEED + 0.6f) - 10.0f, WING_FAR_TINT);
        DrawWing(root, back, WING_FLAP_ANGLE * beat, WHITE);
    }
    if (player.isFocused()) { // Eagle Eye: golden flames rise at the archer's feet while it lasts
        Vector2 feet = { center.x, box.y + box.height - VfxGround(Vfx::POWER_AURA) * FOCUS_AURA_SCALE };
        VfxDraw(Vfx::POWER_AURA, feet, abilities.time, FOCUS_AURA_SCALE, 0.0f, false, WHITE, true);
    }
    if (player.isRetributing()) { // Retribution: red flames, taller with each hit taken
        float scale = RAGE_AURA_SCALE + RAGE_AURA_GROWTH * player.getRetribution();
        Vector2 feet = { center.x, box.y + box.height - VfxGround(Vfx::RAGE_AURA) * scale };
        VfxDraw(Vfx::RAGE_AURA, feet, abilities.time, scale, 0.0f, false, RAGE_AURA_TINT, true);
        // One mark per hit taken above his head, up to the cap
        const float x0 = center.x - RAGE_PIP_STEP * (RETRIBUTION_MAX - 1) / 2.0f;
        for (int i = 0; i < RETRIBUTION_MAX; i++) {
            Vector2 at = { x0 + i * RAGE_PIP_STEP, box.y - 20.0f };
            DrawPoly(at, 4, 7.0f, 0.0f, i < player.getRetribution() ? RAGE_PIP : Fade(BLACK, 0.6f));
            DrawPolyLinesEx(at, 4, 7.0f, 0.0f, 2.0f, i < player.getRetribution() ? WHITE : Fade(RAGE_PIP, 0.8f));
        }
    }
    if (player.hasThorns()) DrawThornShell(player, abilities.time);
    if (player.isCountering()) { // Counter Stance: a ring of steel turning around the swordsman
        const float r = box.height * 0.6f + 3.0f * sinf(abilities.time * 12.0f);
        DrawRing(center, r - 3.0f, r, abilities.time * 400.0f, abilities.time * 400.0f + 300.0f, 32, Fade(STANCE_STEEL, 0.8f));
    }
    if (player.hasBloodMoon()) { // Crimson Moon: a small red moon over his head while the life steal lasts
        const Vector2 moon = { center.x, box.y - 22.0f };
        DrawCircleV(moon, 13.0f, Fade(BLOOD_TINT, 0.25f + 0.1f * sinf(abilities.time * 5.0f)));
        DrawRing(moon, 5.0f, 10.0f, 200.0f, 340.0f, 16, BLOOD_TINT);
    }
}

// Blade Dance's sword, turned around its guard to point along angle (radians)
static void DrawSword(Vector2 guard, float angle, float alpha)
{
    const float size = (float)swordTexture.width * SWORD_SCALE;
    DrawTexturePro(swordTexture, { 0.0f, 0.0f, (float)swordTexture.width, (float)swordTexture.height }, { guard.x, guard.y, size, size },
                   Vector2Scale(SWORD_GUARD, SWORD_SCALE), angle * RAD2DEG + 45.0f, Fade(WHITE, alpha)); // + 45: the sprite points at -45 degrees
}

// A jagged bolt between two points. The seed picks its shape: changing it each frame makes it flicker.
static void DrawBolt(Vector2 from, Vector2 to, int seed, Color color)
{
    const int segments = std::max(2, (int)(Vector2Distance(from, to) / 24.0f));
    const Vector2 normal = Vector2Normalize({ from.y - to.y, to.x - from.x });
    Vector2 previous = from;
    for (int i = 1; i <= segments; i++) {
        float jitter = i == segments ? 0.0f : fmodf(sinf((seed * 31 + i) * 12.9898f) * 43758.5f, 1.0f) * 24.0f; // -24 to 24 pixels
        Vector2 point = Vector2Add(Vector2Lerp(from, to, (float)i / segments), Vector2Scale(normal, jitter));
        DrawLineEx(previous, point, 7.0f, color);
        DrawLineEx(previous, point, 3.0f, Fade(WHITE, color.a / 255.0f));
        previous = point;
    }
}

static void DrawCast(const AbilityCast& cast, const Player& player)
{
    if (cast.shown == NO_ABILITY) return;

    const Ability& ability = ABILITIES[cast.shown];
    const float t = cast.shownTime;
    const bool casting = cast.casting == cast.shown;
    const float progress = std::min(1.0f, t / ability.duration);
    const bool left = cast.target.x < cast.origin.x;
    const Vector2 center = Center(player);

    // Without an effect, a shape is drawn while it lasts
    if (ability.vfx == Vfx::NONE) {
        if (!casting) return;
        switch (ability.shape) {
            case AbilityShape::BEAM: {
                Vector2 end = BeamEnd(cast, ability);
                DrawLineEx(cast.origin, end, ABILITY_BEAM_WIDTH * (1.0f - 0.5f * progress), Fade(ability.color, 0.8f * (1.0f - progress)));
                DrawLineEx(cast.origin, end, ABILITY_BEAM_WIDTH * 0.25f, Fade(WHITE, 1.0f - progress));
                break;
            }
            case AbilityShape::TARGET: // a lasting zone, pulsing with each hit
                DrawCircleV(cast.target, ability.radius, Fade(ability.color, 0.15f + 0.2f * cast.tickTimer / ability.tickInterval));
                DrawRing(cast.target, ability.radius - 6.0f, ability.radius, 0.0f, 360.0f, 48, Fade(ability.color, 0.9f));
                break;
            default:
                DrawCircleV(center, ability.radius * progress, Fade(ability.color, 0.25f * (1.0f - progress)));
                DrawRing(center, ability.radius * progress - 6.0f, ability.radius * progress, 0.0f, 360.0f, 48, Fade(ability.color, 1.0f - progress));
                break;
        }
        return;
    }

    if (ability.shape == AbilityShape::CHAIN) { // a bolt for each leap, a spark on each foe hit
        for (int i = 0; i < cast.links; i++) {
            float local = t - i * ability.tickInterval;
            if (local >= STORM_BOLT_TIME) continue;
            Vector2 from = i > 0 ? cast.linkPoints[i - 1] : cast.origin;
            DrawBolt(from, cast.linkPoints[i], i + (int)(t * 30.0f), Fade(ability.color, 1.0f - powf(local / STORM_BOLT_TIME, 3.0f))); // bright, then gone
        }
        for (int i = 0; i < cast.links; i++) {
            float local = t - i * ability.tickInterval;
            if (local < VfxLength(ability.vfx)) VfxDraw(ability.vfx, cast.linkPoints[i], local, ABILITY_VFX_SCALE, 0.0f, false, WHITE, true);
        }
        return;
    }

    // An effect plays to its end, even after the last hit
    if (t >= std::max(ability.duration, VfxLength(ability.vfx))) return;
    const Vector2 size = VfxSize(ability.vfx);
    const float fade = std::min(1.0f, cast.castTimer / ABILITY_FADE_TIME); // a lasting effect fades out at its end

    switch (ability.shape) {
        case AbilityShape::PROJECTILE: // the effect stands on the ground line of the hero
            if (casting) VfxDraw(ability.vfx, { cast.effect.x, cast.effect.y - ABILITY_PROJECTILE_LIFT }, t, ABILITY_VFX_SCALE, 0.0f, left, Fade(WHITE, fade), true);
            break;
        case AbilityShape::CLONE:
            if (!casting) break;
            if (cast.arrival < 0.0f) {
                player.DrawGhost(cast.effect, PlayerAnimState::DASH, t, left, Fade(CLONE_TINT, 0.7f));
            }
            else { // alternates its two attacks while the blades dance around it
                float dance = t - cast.arrival;
                PlayerAnimState anim = (int)(dance / CLONE_STRIKE_TIME) % 2 == 0 ? PlayerAnimState::ATTACK1 : PlayerAnimState::ATTACK2;
                player.DrawGhost(cast.effect, anim, fmodf(dance, CLONE_STRIKE_TIME), left, Fade(CLONE_TINT, 0.7f * fade));
                VfxDraw(ability.vfx, cast.effect, dance, ABILITY_VFX_SCALE, 0.0f, (int)(dance / CLONE_STRIKE_TIME) % 2 != 0, Fade(WHITE, fade), true);
            }
            break;
        case AbilityShape::BEAM: {
            Vector2 end = BeamEnd(cast, ability);
            if (ability.vfx == Vfx::ARROW) { // one arrow flies the line during the cast, its trail behind it
                if (t >= ability.duration) break;
                Vector2 tip = Vector2Lerp(cast.origin, end, progress);
                Vector2 direction = Vector2Normalize(Vector2Subtract(end, cast.origin));
                DrawLineEx(cast.origin, tip, 6.0f, Fade(ability.color, 0.7f * (1.0f - progress)));
                Vector2 body = Vector2Subtract(tip, Vector2Scale(direction, size.x * ARROW_VFX_SCALE * 0.4f));
                VfxDraw(ability.vfx, body, t, ARROW_VFX_SCALE, atan2f(direction.y, direction.x) * RAD2DEG, false, WHITE, true);
                break;
            }
            VfxDrawAlong(ability.vfx, cast.origin, end, ABILITY_BEAM_WIDTH * 2.5f, t, WHITE);
            break;
        }
        case AbilityShape::TARGET:
            if (casting) DrawRing(cast.target, ability.radius - 3.0f, ability.radius, 0.0f, 360.0f, 48, Fade(ability.color, 0.5f * fade)); // the zone
            if (ability.vfx == Vfx::METEOR) { // three meteors, one after the other, across the zone
                float scale = ability.radius / 75.0f;
                for (int i = 0; i < 3; i++) {
                    float local = (t - i * METEOR_DELAY) * METEOR_SPEEDUP;
                    if (local < 0.0f || local >= VfxLength(ability.vfx)) continue;
                    Vector2 at = { cast.target.x + (i - 1) * ability.radius * 0.6f, cast.target.y - VfxGround(ability.vfx) * scale }; // the impact on the zone's height
                    VfxDraw(ability.vfx, at, local, scale, 0.0f, i == 1, WHITE, false);
                }
            }
            else if (ability.effect == AbilityEffect::PULL) { // the arrow flies to the zone, then a vortex turns around it
                if (!casting) break;
                if (t < GRAVITY_FLIGHT_TIME) {
                    Vector2 direction = Vector2Normalize(Vector2Subtract(cast.target, cast.origin));
                    Vector2 tip = Vector2Lerp(cast.origin, cast.target, t / GRAVITY_FLIGHT_TIME);
                    VfxDraw(Vfx::ARROW, tip, t, ARROW_VFX_SCALE, atan2f(direction.y, direction.x) * RAD2DEG, false, WHITE, true);
                    break;
                }
                float open = std::min(1.0f, (t - GRAVITY_FLIGHT_TIME) / GRAVITY_OPEN_TIME); // the vortex grows from the arrow
                float scale = open * 2.0f * ability.radius / GRAVITY_WELL_VISIBLE;
                VfxDraw(ability.vfx, cast.target, t, scale, 0.0f, false, Fade(WHITE, fade), true);
                VfxDraw(Vfx::ARROW, cast.target, t, ARROW_VFX_SCALE, 90.0f, false, Fade(WHITE, fade), true); // planted, pointing down
            }
            else if (casting) { // arrows falling on the zone while it lasts, pointing down
                for (int i = 0; i < RAIN_ARROWS; i++) {
                    float phase = fmodf(t + i * 0.137f, RAIN_FALL_TIME) / RAIN_FALL_TIME;
                    float x = cast.target.x + (fmodf(i * 0.37f, 1.0f) - 0.5f) * 1.8f * ability.radius;
                    float y = cast.target.y + ability.radius * 0.3f - RAIN_HEIGHT * (1.0f - phase);
                    VfxDraw(ability.vfx, { x, y }, t, ARROW_VFX_SCALE, 90.0f, false, Fade(WHITE, fade), true);
                }
            }
            break;
        case AbilityShape::BLADES: // a sword at each side, swinging outward at every hit
            if (!casting) break;
            for (int side = -1; side <= 1; side += 2) {
                Vector2 hilt = { center.x + side * BLADE_OFFSET, center.y - 10.0f + 6.0f * sinf(t * 4.0f + side) }; // hovering
                float swing = sinf(fmodf(t, ability.tickInterval) / ability.tickInterval * PI); // out and back, once per hit
                float angle = (-90.0f + side * (25.0f + 120.0f * swing)) * DEG2RAD; // tip up at rest, down outward at the strike
                float alpha = std::min(1.0f, t / 0.15f) * fade;
                VfxDraw(ability.vfx, { hilt.x + side * 30.0f, hilt.y }, t * VfxLength(ability.vfx) / ability.tickInterval, BLADE_SLASH_SCALE, 0.0f, side < 0, Fade(WHITE, alpha), true);
                DrawSword(hilt, angle, alpha);
            }
            break;
        case AbilityShape::AROUND: {
            // Grows with the radius; a ground effect stands on the hero's feet
            float scale = std::min(ABILITY_VFX_MAX_SCALE, 2.0f * ability.radius / size.x);
            Rectangle box = player.getHitbox();
            Vector2 at = VfxGround(ability.vfx) > 0.0f ? Vector2{ center.x, box.y + box.height - VfxGround(ability.vfx) * scale } : center;
            VfxDraw(ability.vfx, at, t, scale, 0.0f, false, WHITE, false);
            break;
        }
        case AbilityShape::SELF: { // a burst on the hero when cast, standing on his feet if it has a ground
            const Rectangle box = player.getHitbox();
            const float ground = VfxGround(ability.vfx) * ABILITY_VFX_SCALE;
            VfxDraw(ability.vfx, ground > 0.0f ? Vector2{ center.x, box.y + box.height - ground } : center, t, ABILITY_VFX_SCALE, 0.0f, false, WHITE, false);
            break;
        }
        case AbilityShape::CHAIN: break; // drawn above
        case AbilityShape::CRESCENT: { // the half circle flashes red, the cut sweeps it
            const float a0 = left ? 90.0f : -90.0f;
            if (casting) DrawCircleSector(cast.origin, ability.radius, a0, a0 + 180.0f, 32, Fade(ability.color, 0.25f * (1.0f - progress)));
            if (casting) DrawRing(cast.origin, ability.radius - 8.0f, ability.radius, a0, a0 + 180.0f, 32, Fade(ability.color, 0.8f * (1.0f - progress)));
            VfxDraw(ability.vfx, { cast.origin.x + (left ? -0.4f : 0.4f) * ability.radius, cast.origin.y - 20.0f }, t, SCYTHE_SCALE, 0.0f, left, BLOOD_TINT, false);
            break;
        }
        case AbilityShape::FISSURE: { // clusters of spikes rise one after the other on the ground, away from him
            const float feet = cast.origin.y + player.getHitbox().height / 2.0f - VfxGround(ability.vfx) * SPIKE_SCALE;
            for (int i = 0; i < SPIKE_CLUSTERS; i++) {
                const float local = t - i * SPIKE_DELAY;
                const float x = cast.origin.x + (left ? -1.0f : 1.0f) * (i + 0.5f) * ability.radius / SPIKE_CLUSTERS;
                if (local >= 0.0f) VfxDraw(ability.vfx, { x, feet }, local, SPIKE_SCALE, 0.0f, i % 2 != 0, WHITE, false);
            }
            break;
        }
    }
}

void AbilitiesDraw(const Abilities& abilities, const Player& player)
{
    for (const AbilityCast& cast : abilities.casts) DrawCast(cast, player);
}

bool DrawLearnedAbilities(const Abilities& abilities, Vector2 corner)
{
    const float size = 48.0f;
    float x = corner.x;
    for (const AbilitySlot& slot : abilities.slots) {
        if (slot.ability == NO_ABILITY) continue;
        DrawAbilityIcon(slot.ability, { x + size / 2.0f, corner.y + size / 2.0f }, 2, true);
        DrawIconCount(slot.level, { x + size, corner.y + size });
        x += size + 6.0f;
    }
    return x > corner.x;
}

// An empty slot, until an ability is learned there
static void DrawPadlock(Vector2 center)
{
    DrawRing({ center.x, center.y - 6.0f }, 7.0f, 10.0f, 180.0f, 360.0f, 16, GRAY);
    DrawRectangleRec({ center.x - 13.0f, center.y - 6.0f, 26.0f, 20.0f }, GRAY);
    DrawCircleV({ center.x, center.y + 2.0f }, 3.0f, BLACK);
}

// Still going: the cast itself, or what it left on the hero (Eagle Eye, Retribution, the Taunt's thorns, Rampart's barrier)
static bool SlotActive(const Abilities& abilities, int i, const Player& player)
{
    const AbilitySlot& slot = abilities.slots[i];
    if (slot.ability == NO_ABILITY) return false;
    if (abilities.casts[i].casting != NO_ABILITY) return true;
    switch (ABILITIES[slot.ability].effect) {
        case AbilityEffect::FOCUS:       return player.isFocused();
        case AbilityEffect::RETRIBUTION: return player.isRetributing();
        case AbilityEffect::TAUNT:       return player.hasThorns();
        case AbilityEffect::BARRIER:     return player.hasBarrier();
        case AbilityEffect::INVISIBLE:   return player.isInvisible();
        case AbilityEffect::GLIDE:       return player.isGliding();
        case AbilityEffect::BLOOD_MOON:  return player.hasBloodMoon();
        case AbilityEffect::COUNTER:     return player.isCountering();
        default:                         return false;
    }
}

// A point at distance d along the border of a square, clockwise from its top left corner
static Vector2 AlongBorder(Rectangle box, float d)
{
    const float size = box.width;
    d = fmodf(d, 4.0f * size);
    if (d < size) return { box.x + d, box.y };
    if (d < 2.0f * size) return { box.x + size, box.y + d - size };
    if (d < 3.0f * size) return { box.x + 3.0f * size - d, box.y + size };
    return { box.x, box.y + 4.0f * size - d };
}

// A golden glow that pulses around the slot, and two sparks running along its border
static void DrawActiveGlow(Rectangle box, float time)
{
    const float pulse = 0.6f + 0.4f * sinf(time * 8.0f);
    for (int k = 1; k <= 3; k++)
        DrawRectangleLinesEx({ box.x - 2.0f * k, box.y - 2.0f * k, box.width + 4.0f * k, box.height + 4.0f * k }, 2.0f, Fade(GOLD, (0.6f - 0.15f * k) * pulse));
    DrawRectangleLinesEx(box, 2.0f, GOLD);
    for (int s = 0; s < 2; s++) {
        Vector2 spark = AlongBorder(box, time * 1.5f * 4.0f * box.width + s * 2.0f * box.width);
        DrawCircleV(spark, 7.0f, Fade(GOLD, 0.45f));
        DrawCircleV(spark, 3.5f, WHITE);
    }
}

void AbilitiesDrawHud(const Abilities& abilities, const Player& player)
{
    const Stats stats = player.getStats();
    const float size = 64.0f;
    const float gap = 10.0f;
    const float width = ABILITY_SLOTS * size + (ABILITY_SLOTS - 1) * gap;
    const float x0 = (GetScreenWidth() - width) / 2.0f;
    const float y = GetScreenHeight() - size - 14.0f;

    const Rectangle mana = { x0, y - 24.0f, width, 16.0f };
    DrawRectangleRec(mana, Fade(BLACK, 0.6f));
    DrawRectangleRec({ mana.x, mana.y, mana.width * stats.currentMana / stats.maxMana, mana.height }, BLUE);
    DrawRectangleLinesEx(mana, 2.0f, WHITE);

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        const AbilitySlot& slot = abilities.slots[i];
        Rectangle box = { x0 + i * (size + gap), y, size, size };

        DrawRectangleRec(box, Fade(BLACK, 0.6f));

        if (slot.ability != NO_ABILITY) {
            const Ability& ability = ABILITIES[slot.ability];
            bool affordable = stats.currentMana >= ability.manaCost;

            DrawAbilityIcon(slot.ability, { box.x + size / 2.0f, box.y + 27.0f }, 2, affordable);
            const char* level = TextFormat("%d", slot.level); // on a dark patch: some icons are light
            DrawRectangle((int)box.x + 46, (int)box.y + 2, MeasureText(level, 20) + 4, 20, Fade(BLACK, 0.7f));
            DrawText(level, (int)box.x + 48, (int)box.y + 2, 20, WHITE);
            // A long name loses the space between its letters, the font keeps its size to stay sharp
            float spacing = MeasureText(ability.name, 10) > size - 2.0f ? 0.0f : 1.0f;
            float nameWidth = MeasureTextEx(GetFontDefault(), ability.name, 10.0f, spacing).x;
            DrawTextEx(GetFontDefault(), ability.name, { floorf(box.x + (size - nameWidth) / 2.0f), box.y + 52.0f }, 10.0f, spacing, WHITE);

            float ratio = slot.cooldown / (ability.cooldown * stats.abilityCooldown);
            DrawRectangleRec({ box.x, box.y, size, size * std::min(1.0f, ratio) }, Fade(BLACK, 0.7f));
        }
        else {
            DrawPadlock({ box.x + size / 2.0f, box.y + 32.0f });
        }

        DrawRectangleLinesEx(box, 2.0f, WHITE);
        if (SlotActive(abilities, i, player)) DrawActiveGlow(box, abilities.time);
        DrawShadowedText(SLOT_LABELS[i], (int)box.x + 6, (int)box.y + 2, 20, GOLD);
    }
}

void RollAbilities(Run& run, Hero hero)
{
    int available[ABILITY_COUNT];
    int count = 0;
    for (int i = 0; i < ABILITY_COUNT; i++) {
        if (ABILITIES[i].heroes & HeroBit(hero)) available[count++] = i;
    }

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        std::swap(available[i], available[GetRandomValue(i, count - 1)]);
        run.choices[i] = available[i];
    }
}

static const AbilitySlot* FindAbility(const Abilities& abilities, int ability)
{
    const AbilitySlot* slot = std::find_if(std::begin(abilities.slots), std::end(abilities.slots), [=](const AbilitySlot& s) { return s.ability == ability; });
    return slot == std::end(abilities.slots) ? nullptr : slot;
}

void ReplaceAbility(Abilities& abilities, int slot, int ability)
{
    abilities.slots[slot] = { ability, 1, 0.0f };
}

// The wizard's bolts are weak: without a spell he would wait until level 10 to clear a crowd
void LearnStartingAbility(Abilities& abilities, Hero hero)
{
    if (hero == Hero::WIZARD) LearnAbility(abilities, ARCANE_RAY);
}

bool LearnAbility(Abilities& abilities, int ability)
{
    for (AbilitySlot& slot : abilities.slots) {
        if (slot.ability != ability) continue;
        slot.level++;
        return true;
    }

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        if (abilities.slots[i].ability != NO_ABILITY) continue;
        ReplaceAbility(abilities, i, ability);
        return true;
    }

    return false;
}

// The card of choice i, once its intro has started
static bool MenuBox(int i, int ability, float time, Rectangle& box)
{
    box = { (GetScreenWidth() - 640.0f) / 2.0f, 280.0f + i * 100.0f, 640.0f, 80.0f };
    if (!CardIntro(box, i, time)) return false;

    DrawRectangleRec(box, Fade(DARKPURPLE, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, WHITE);
    DrawAbilityIcon(ability, { box.x + 44.0f, box.y + 40.0f }, 3, true);
    return true;
}

void DrawAbilityMenu(const Run& run, const Abilities& abilities, float time)
{
    DrawMenuTitle("NEW ABILITY", 190.0f, 50.0f, GOLD, time, true);

    for (int i = 0; i < UPGRADE_CHOICES; i++) {
        const Ability& ability = ABILITIES[run.choices[i]];
        const AbilitySlot* owned = FindAbility(abilities, run.choices[i]);
        Rectangle box;
        if (!MenuBox(i, run.choices[i], time, box)) continue;

        const char* title = owned ? TextFormat("[%d]  %s  level %d -> %d", i + 1, ability.name, owned->level, owned->level + 1) : TextFormat("[%d]  %s  (new)", i + 1, ability.name);
        DrawText(title, (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(TextFormat("%s - %.0f mana, %.0f s", ability.description, ability.manaCost, ability.cooldown), (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }
}

void DrawReplaceMenu(const Run& run, const Abilities& abilities, float time)
{
    DrawMenuTitle(TextFormat("Replace with %s?", ABILITIES[run.pendingAbility].name), 190.0f, 50.0f, GOLD, time, false);

    for (int i = 0; i < ABILITY_SLOTS; i++) {
        const Ability& ability = ABILITIES[abilities.slots[i].ability];
        Rectangle box;
        if (!MenuBox(i, abilities.slots[i].ability, time, box)) continue;

        DrawText(TextFormat("[%d]  %s  level %d", i + 1, ability.name, abilities.slots[i].level), (int)box.x + 90, (int)box.y + 10, 30, WHITE);
        DrawText(ability.description, (int)box.x + 90, (int)box.y + 48, 20, LIGHTGRAY);
        DrawCardShine(box, i, time);
    }

    DrawText("[4]  Go back", (GetScreenWidth() - MeasureText("[4]  Go back", 30)) / 2, 590, 30, WHITE);
}

const char* AbilityName(int ability)
{
    return ABILITIES[ability].name;
}

// The codex: every ability of a hero, its numbers read from the table and the constants
static_assert(std::size(ABILITIES) == 20, "a new ability needs its text in AbilityDetails");

static void AbilityDetails(int index, char* out, size_t size)
{
    const Ability& a = ABILITIES[index];
    switch (index) {
        case 0: // Wings
            snprintf(out, size, "Wings spread on her back: she rises straight up to %.0f px above the ground and flies for %.1f s, out of reach of the foes on the ground, not of flyers and spores. "
                                "She moves freely, and each of her shots fires %d arrows at the %d nearest foes.",
                     GLIDE_HEIGHT, GLIDE_TIME, FLIGHT_TARGETS, FLIGHT_TARGETS);
            return;
        case 1: // Wind Slash
            snprintf(out, size, "A tornado runs along the ground at %.0f px/s for %.1f s, hitting and pushing back what it crosses. He attacks again after %.1f s.",
                     a.speed, a.duration, ABILITY_THROW_TIME);
            return;
        case 2: // Phantom Dance
            snprintf(out, size, "His ghost rushes at %.0f px/s to the nearest foe, stops at the first one in its way, and strikes around it until %.1f s are over. He attacks again after %.1f s.",
                     a.speed, a.duration, ABILITY_THROW_TIME);
            return;
        case 3: // Iaido
            snprintf(out, size, "One draw toward the line that holds the most foes: cuts through all of them and carries him about %.0f px, untouchable.", a.speed * a.duration);
            return;
        case 4: // Arcane Ray
            snprintf(out, size, "A ray %.0f px wide through every foe in line, aimed at the line that holds the most.", ABILITY_BEAM_WIDTH);
            return;
        case 5: // Fire Rain
            snprintf(out, size, "Fire falls for %.1f s on the thickest crowd within %.0f px, and stays there.", a.duration, ATTACK_RANGE);
            return;
        case 6: // Frost Nova
            snprintf(out, size, "Pushes back the foes around him and slows them to %.0f%% of their speed for %.0f s.", ENEMY_SLOW_FACTOR * 100.0f, a.slow);
            return;
        case 7: // Gravity Arrow
            snprintf(out, size, "An arrow opens a field for %.1f s on the thickest crowd. Each hit pulls the foes in it %.0f%% of the way to its center; "
                                "they deal %.0f%% damage for %.0f s. She shoots again at once.",
                     a.duration, GRAVITY_PULL * 100.0f, TAUNT_WEAKEN_FACTOR * 100.0f, TAUNT_WEAKEN_TIME);
            return;
        case 8: // Arrow Rain
            snprintf(out, size, "Arrows fall for %.1f s on the thickest crowd. The foes hit lose %.0f%% of their armor for %.0f s, renewed by each hit.",
                     a.duration, SHRED_ARMOR * 100.0f, SHRED_TIME);
            return;
        case 9: // Blade Dance
            snprintf(out, size, "Two swords hover %.0f px from his sides, follow him and strike outward for %.0f s, pushing back a little. He keeps attacking.",
                     BLADE_OFFSET, a.duration);
            return;
        case 10: // Taunt
            snprintf(out, size, "Pulls the foes hit %.0f%% of the way to him; they deal %.0f%% damage for %.0f s. Heals %.1f%% of his max health per foe, %d counted at most. "
                                "Thorns for %.0f s: each foe touching him takes %.0f%% of his toughness every %.1f s.",
                     TAUNT_PULL * 100.0f, TAUNT_WEAKEN_FACTOR * 100.0f, TAUNT_WEAKEN_TIME, TAUNT_HEAL * 100.0f, TAUNT_HEAL_ENEMIES,
                     THORNS_TIME, THORNS_DAMAGE * 100.0f, KNIGHT_AURA_TICK);
            return;
        case 11: // Rampart
            snprintf(out, size, "Pushes back and raises a barrier that absorbs %.0f%% of his max health, for %.0f s at most. "
                                "While it holds, it sends the spores back: each hits for %.0f%% of his toughness.",
                     RAMPART_BARRIER * 100.0f, RAMPART_TIME, RAMPART_REFLECT * 100.0f);
            return;
        case 12: // Retribution
            snprintf(out, size, "For %.0f s, each hit he takes, even on the barrier, adds +%.0f%% to all his damage, up to +%.0f%%. Dodged or blocked hits do not count.",
                     RETRIBUTION_TIME, RETRIBUTION_PER_HIT * 100.0f, RETRIBUTION_PER_HIT * RETRIBUTION_MAX * 100.0f);
            return;
        case 13: // Time Stop
            snprintf(out, size, "Freezes the foes hit for up to %.1f s, less for those that resist knockback, and erases the enemy shots in the circle.", TIME_STOP_STUN);
            return;
        case 14: // Eagle Eye
            snprintf(out, size, "For %.0f s: +%.0f%% attack speed and +%.0f points of critical damage.", FOCUS_TIME, FOCUS_ATTACK_SPEED * 100.0f, FOCUS_CRIT_DAMAGE * 100.0f);
            return;
        case 16: // Invisibility
            snprintf(out, size, "For %.0f s he is untouchable and nearly unseen: the foes go and shoot where he vanished. He keeps attacking.", INVISIBILITY_TIME);
            return;
        case 15: // Storm Arrow
            snprintf(out, size, "Hits the nearest foe, then leaps to the nearest one not hit yet, %.0f px away at most: %d foes. Only foes on screen count. She shoots again at once.",
                     a.radius, STORM_LINKS);
            return;
        case 17: // Crimson Moon
            snprintf(out, size, "A red cut sweeps the half circle on the side that holds the most foes, pushing them back. Then for %.0f s his life steal is x%.0f.",
                     BLOOD_MOON_TIME, BLOOD_MOON_STEAL);
            return;
        case 18: // Counter Stance
            snprintf(out, size, "For %.1f s he parries every hit: none hurts him, and each one strikes back the foes within %.0f px, pushing them away.", COUNTER_TIME, a.radius);
            return;
        case 19: // Earthbreaker
            snprintf(out, size, "Spikes rise on the side with the most foes and stun those within %.0f px of his height for up to %.1f s, less if they resist knockback.",
                     EARTHBREAKER_HEIGHT, EARTHBREAKER_STUN);
            return;
    }
    if (size > 0) out[0] = '\0';
}

// Mana, cooldown, damage and area, in one line
static void AbilityStats(const Ability& a, char* out, size_t size)
{
    const char* base = OnToughness(a) ? "toughness" : "damage";
    const float ratio = a.damage * 100.0f;
    const int hits = a.tickInterval < a.duration ? (int)(a.duration / a.tickInterval + 0.5f) : 1;
    char damage[64] = "no damage";
    if (a.damage > 0.0f) {
        if (a.shape == AbilityShape::CHAIN) snprintf(damage, sizeof damage, "%.0f%% %s per foe", ratio, base);
        else if (a.shape == AbilityShape::PROJECTILE || a.shape == AbilityShape::CLONE) snprintf(damage, sizeof damage, "%.0f%% %s every %g s", ratio, base, a.tickInterval);
        else if (hits > 1) snprintf(damage, sizeof damage, "%.0f%% %s x %d hits", ratio, base, hits);
        else snprintf(damage, sizeof damage, "%.0f%% %s", ratio, base);
    }
    char area[64] = "";
    switch (a.shape) {
        case AbilityShape::AROUND:     snprintf(area, sizeof area, "radius %.0f px around him", a.radius); break;
        case AbilityShape::BEAM:       snprintf(area, sizeof area, "a %.0f px line", a.radius); break;
        case AbilityShape::TARGET:     snprintf(area, sizeof area, "radius %.0f px, aimed", a.radius); break;
        case AbilityShape::PROJECTILE: snprintf(area, sizeof area, "radius %.0f px, moving", a.radius); break;
        case AbilityShape::CLONE:      snprintf(area, sizeof area, "radius %.0f px around the ghost", a.radius); break;
        case AbilityShape::SELF:       snprintf(area, sizeof area, "on self"); break;
        case AbilityShape::CHAIN:      snprintf(area, sizeof area, "leaps of %.0f px", a.radius); break;
        case AbilityShape::BLADES:     snprintf(area, sizeof area, "two circles of %.0f px", a.radius); break;
        case AbilityShape::CRESCENT:   snprintf(area, sizeof area, "half circle of %.0f px, aimed", a.radius); break;
        case AbilityShape::FISSURE:    snprintf(area, sizeof area, "a %.0f px strip of ground", a.radius); break;
    }
    snprintf(out, size, "%.0f mana    %g s cooldown    %s    %s", a.manaCost, a.cooldown, damage, area);
}

// What a level adds, as in StartCast and the storm's links
static void AbilityPerLevel(const Ability& a, char* out, size_t size)
{
    const float bonus = ABILITY_LEVEL_BONUS * 100.0f;
    if (a.effect == AbilityEffect::FOCUS || a.effect == AbilityEffect::RETRIBUTION || a.effect == AbilityEffect::INVISIBLE || a.effect == AbilityEffect::GLIDE) snprintf(out, size, "Each level: +%.0f%% duration.", bonus);
    else if (a.effect == AbilityEffect::BLOOD_MOON) snprintf(out, size, "Each level: +%.0f%% damage and life steal duration.", bonus);
    else if (a.shape == AbilityShape::CHAIN) snprintf(out, size, "Each level: +%.0f%% damage and +%d foe, %d at most.", bonus, STORM_LINKS_PER_LEVEL, STORM_LINKS_MAX);
    else snprintf(out, size, "Each level: +%.0f%% damage.", bonus);
}

void DrawAbilityCodex(Hero hero, Rectangle area)
{
    float y = area.y;
    for (int i = 0; i < ABILITY_COUNT; i++) {
        const Ability& a = ABILITIES[i];
        if ((a.heroes & HeroBit(hero)) == 0) continue;
        const float x = area.x + 64.0f, width = area.width - 64.0f;
        DrawAbilityIcon(i, { area.x + 24.0f, y + 24.0f }, 2, true);
        DrawText(a.name, (int)x, (int)y, 22, GOLD);
        DrawText(a.description, (int)x + MeasureText(a.name, 22) + 16, (int)y + 4, 18, LIGHTGRAY);

        char text[512], more[128];
        AbilityStats(a, text, sizeof text);
        DrawText(text, (int)x, (int)y + 26, 16, SKYBLUE);
        AbilityDetails(i, text, sizeof text);
        AbilityPerLevel(a, more, sizeof more);
        snprintf(text + strlen(text), sizeof text - strlen(text), " %s", more);
        y += 48.0f + DrawWrapped(text, x, y + 46.0f, width, 16, 19, WHITE) * 19.0f + 8.0f;
    }
}
