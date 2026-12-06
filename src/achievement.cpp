#include "../include/achievement.hpp"
#include "../include/audio.hpp"
#include "../include/ui.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iterator>

enum Id { // in rows of four, as on the screen
    SWORDSMAN_VETERAN, WIZARD_VETERAN, ARCHER_VETERAN, KNIGHT_VETERAN,
    SWORDSMAN_MASTER, WIZARD_MASTER, ARCHER_MASTER, KNIGHT_MASTER,
    LAST_NIGHT, UNTOUCHABLE, PURIST, ASCETIC,
    SLAYER, MASSACRE, EXTERMINATOR, ANNIHILATOR,
    WARLORDS_FALL, WARLORD_SLAYER, SILENCE_THE_SUMMONER, WITCH_HUNTER,
    ELITE_HUNTER, GIANT_SLAYER, TREASURE_HUNTER, CLOSE_CALL,
    BLOODTHIRSTY, RESONANT, SKY_HUNTER, UNBREAKABLE,
    ASCENDED, TRANSCENDENT, SPELL_MASTER, ARCHMAGE,
    FULL_ARSENAL, TIMELESS, BULWARK, RAZORS_EDGE,
    DEVASTATOR, DEVOTED, NIGHT_OWL, COLLECTOR
};

// id: in the save file, and the icon assets/icons/ach-<id with dashes>.png. text: shown with the number "shown".
// counted: over every run, shown with a progress bar while locked.
struct Achievement {
    const char* id;
    const char* icon;
    const char* name;
    const char* text;
    int         shown;
    int         goal;
    bool        counted;
};

// In the order of Id
static const Achievement ACHIEVEMENTS[] = {
    { "swordsman_veteran", "ach-swordsman-veteran", "Swordsman Veteran", "Survive %d minutes as the swordsman.", ACH_VETERAN_TIME / 60, ACH_VETERAN_TIME, false },
    { "wizard_veteran", "ach-wizard-veteran", "Wizard Veteran", "Survive %d minutes as the wizard.", ACH_VETERAN_TIME / 60, ACH_VETERAN_TIME, false },
    { "archer_veteran", "ach-archer-veteran", "Archer Veteran", "Survive %d minutes as the archer.", ACH_VETERAN_TIME / 60, ACH_VETERAN_TIME, false },
    { "knight_veteran", "ach-knight-veteran", "Knight Veteran", "Survive %d minutes as the knight.", ACH_VETERAN_TIME / 60, ACH_VETERAN_TIME, false },
    { "swordsman_master", "ach-swordsman-master", "Swordsman Master", "Survive %d minutes as the swordsman.", ACH_MASTER_TIME / 60, ACH_MASTER_TIME, false },
    { "wizard_master", "ach-wizard-master", "Wizard Master", "Survive %d minutes as the wizard.", ACH_MASTER_TIME / 60, ACH_MASTER_TIME, false },
    { "archer_master", "ach-archer-master", "Archer Master", "Survive %d minutes as the archer.", ACH_MASTER_TIME / 60, ACH_MASTER_TIME, false },
    { "knight_master", "ach-knight-master", "Knight Master", "Survive %d minutes as the knight.", ACH_MASTER_TIME / 60, ACH_MASTER_TIME, false },
    { "last_night", "ach-last-night", "Last Night", "Survive %d minutes with any hero.", ACH_LAST_NIGHT_TIME / 60, ACH_LAST_NIGHT_TIME, false },
    { "untouchable", "ach-untouchable", "Untouchable", "Survive the first %d minutes without losing health.", ACH_UNTOUCHED_TIME / 60, ACH_UNTOUCHED_TIME, false },
    { "purist", "ach-purist", "Purist", "Survive the first %d minutes without casting a spell.", ACH_PURIST_TIME / 60, ACH_PURIST_TIME, false },
    { "ascetic", "ach-ascetic", "Ascetic", "Survive %d minutes without opening a chest.", ACH_ASCETIC_TIME / 60, ACH_ASCETIC_TIME, false },
    { "slayer", "ach-slayer", "Slayer", "Kill %d foes in one run.", ACH_RUN_KILLS, ACH_RUN_KILLS, false },
    { "massacre", "ach-massacre", "Massacre", "Kill %d foes in one run.", ACH_MASSACRE_KILLS, ACH_MASSACRE_KILLS, false },
    { "exterminator", "ach-exterminator", "Exterminator", "Kill %d foes over all your runs.", ACH_TOTAL_KILLS, ACH_TOTAL_KILLS, true },
    { "annihilator", "ach-annihilator", "Annihilator", "Kill %d foes over all your runs.", ACH_ALL_KILLS, ACH_ALL_KILLS, true },
    { "warlords_fall", "ach-warlords-fall", "Warlord's Fall", "Kill the Goblin Warlord.", 0, 1, false },
    { "warlord_slayer", "ach-warlord-slayer", "Warlord Slayer", "Kill %d Goblin Warlords in one run.", ACH_WARLORDS, ACH_WARLORDS, false },
    { "silence_the_summoner", "ach-silence-the-summoner", "Silence the Summoner", "Kill %d Evil Wizards in one run.", ACH_RUN_SUMMONERS, ACH_RUN_SUMMONERS, false },
    { "witch_hunter", "ach-witch-hunter", "Witch Hunter", "Kill %d Evil Wizards over all your runs.", ACH_SUMMONERS, ACH_SUMMONERS, true },
    { "elite_hunter", "ach-elite-hunter", "Elite Hunter", "Kill %d elites over all your runs.", ACH_ELITES, ACH_ELITES, true },
    { "giant_slayer", "ach-giant-slayer", "Giant Slayer", "Kill %d elites in one run.", ACH_RUN_ELITES, ACH_RUN_ELITES, false },
    { "treasure_hunter", "ach-treasure-hunter", "Treasure Hunter", "Open %d chests over all your runs.", ACH_CHESTS, ACH_CHESTS, true },
    { "close_call", "ach-close-call", "Close Call", "Fall under %d%% health, then heal back to full.", (int)(ACH_CLOSE_CALL * 100.0f), 1, false },
    { "bloodthirsty", "ach-bloodthirsty", "Bloodthirsty", "Fill the swordsman's Rage: %d stacks.", RAGE_MAX, RAGE_MAX, false },
    { "resonant", "ach-resonant", "Resonant", "Reach %d stacks of Resonance with the wizard.", ACH_RESONANCE, ACH_RESONANCE, false },
    { "sky_hunter", "ach-sky-hunter", "Sky Hunter", "Kill %d foes while the archer flies, over all your runs.", ACH_FLIGHT_KILLS, ACH_FLIGHT_KILLS, true },
    { "unbreakable", "ach-unbreakable", "Unbreakable", "Fill the knight's Retribution: %d hits taken.", RETRIBUTION_MAX, RETRIBUTION_MAX, false },
    { "ascended", "ach-ascended", "Ascended", "Reach level %d.", ACH_LEVEL, ACH_LEVEL, false },
    { "transcendent", "ach-transcendent", "Transcendent", "Reach level %d.", ACH_HIGH_LEVEL, ACH_HIGH_LEVEL, false },
    { "spell_master", "ach-spell-master", "Spell Master", "Raise a spell to level %d.", ACH_SPELL_LEVEL, ACH_SPELL_LEVEL, false },
    { "archmage", "ach-archmage", "Archmage", "Raise a spell to level %d.", ACH_ARCHMAGE_LEVEL, ACH_ARCHMAGE_LEVEL, false },
    { "full_arsenal", "ach-full-arsenal", "Full Arsenal", "Have three spells at level %d or more at once.", ACH_ARSENAL_LEVEL, ABILITY_SLOTS, false },
    { "timeless", "ach-timeless", "Timeless", "Bring the spell cooldowns down to their floor.", 0, 1, false },
    { "bulwark", "ach-bulwark", "Bulwark", "Hold %d Shields at once.", ACH_KEPT_ITEMS, ACH_KEPT_ITEMS, false },
    { "razors_edge", "ach-razors-edge", "Razor's Edge", "Hold %d Whetstones at once.", ACH_KEPT_ITEMS, ACH_KEPT_ITEMS, false },
    { "devastator", "ach-devastator", "Devastator", "Deal %d damage in a single hit.", ACH_BIG_HIT, ACH_BIG_HIT, false },
    { "devoted", "ach-devoted", "Devoted", "Play %d runs.", ACH_RUNS, ACH_RUNS, true },
    { "night_owl", "ach-night-owl", "Night Owl", "Survive %d minutes over all your runs.", ACH_PLAY_MINUTES, ACH_PLAY_MINUTES, true },
    { "collector", "ach-collector", "Collector", "Unlock every other achievement.", 0, ACHIEVEMENT_COUNT - 1, true },
};
static_assert(std::size(ACHIEVEMENTS) == ACHIEVEMENT_COUNT, "one entry per achievement, in the order of Id");
static_assert(COLLECTOR == ACHIEVEMENT_COUNT - 1, "the Collector comes last: it counts the others, after their unlocks of the frame");
static_assert(ABILITY_SLOTS == 3, "Full Arsenal's text says three spells");

static const char* COUNTER_IDS[] = { "kills", "elites", "flight_kills", "chests", "summoners", "runs", "seconds" };
static_assert(std::size(COUNTER_IDS) == (int)Counter::COUNT, "one name per counter");

static const char* SAVE_PATH = "achievements.txt";
static Texture2D icons[ACHIEVEMENT_COUNT] = {};

void AchievementIconsLoad()
{
    for (int i = 0; i < ACHIEVEMENT_COUNT; i++) icons[i] = LoadIcon(ACHIEVEMENTS[i].icon);
}

void AchievementIconsUnload()
{
    for (Texture2D& icon : icons) UnloadTexture(icon);
}

static bool IsUnlocked(const Achievements& a, int i) { return a.unlocked[i][0] != '\0'; }

// One line per counter, then one per unlocked achievement with its day. The file can be edited by hand.
static void Save(const Achievements& a)
{
    char text[4096];
    int length = snprintf(text, sizeof text, "# Last Night achievements: counters over every finished run, then each unlocked achievement and its day\n");
    for (int c = 0; c < (int)Counter::COUNT; c++) length += snprintf(text + length, sizeof text - length, "%s %d\n", COUNTER_IDS[c], a.totals[c]);
    for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
        if (IsUnlocked(a, i)) length += snprintf(text + length, sizeof text - length, "%s %s\n", ACHIEVEMENTS[i].id, a.unlocked[i]);
    }
    if (!SaveFileText(SAVE_PATH, text)) TraceLog(LOG_WARNING, "Achievements not saved");
}

void AchievementsLoad(Achievements& a)
{
    a = Achievements{};
    if (!FileExists(SAVE_PATH)) return; // first launch
    char* text = LoadFileText(SAVE_PATH);
    if (text == nullptr) return;

    for (const char* line = text; *line != '\0';) {
        const char* end = strchr(line, '\n');
        const size_t length = end ? (size_t)(end - line) : strlen(line);
        char buffer[128] = "", key[64] = "", value[64] = "";
        memcpy(buffer, line, std::min(length, sizeof buffer - 1));
        line += end ? length + 1 : length;
        if (buffer[0] == '#' || sscanf_s(buffer, "%63s %63s", key, (unsigned)sizeof key, value, (unsigned)sizeof value) != 2) continue; // a comment or a broken line

        for (int c = 0; c < (int)Counter::COUNT; c++) {
            if (strcmp(key, COUNTER_IDS[c]) == 0) a.totals[c] = std::max(0, atoi(value));
        }
        for (int i = 0; i < ACHIEVEMENT_COUNT; i++) {
            if (strcmp(key, ACHIEVEMENTS[i].id) == 0) snprintf(a.unlocked[i], sizeof a.unlocked[i], "%s", value);
        }
    }
    UnloadFileText(text);
}

void AchievementsStartRun(Achievements& a)
{
    a.runOpen = true;
    a.runChests = 0;
    a.runSeconds = 0;
    a.runLow = false;
}

// What the run going on adds to a counter
static int RunCount(const Achievements& a, const Player& player, Counter counter)
{
    if (!a.runOpen) return 0;
    const RunTally& tally = player.getTally();
    switch (counter) {
        case Counter::KILLS:        return tally.kills;
        case Counter::ELITES:       return tally.elites;
        case Counter::FLIGHT_KILLS: return tally.flightKills;
        case Counter::CHESTS:       return a.runChests;
        case Counter::SUMMONERS:    return tally.summoners;
        case Counter::RUNS:         return 1;
        case Counter::SECONDS:      return a.runSeconds;
        case Counter::COUNT:        break;
    }
    return 0;
}

static int Total(const Achievements& a, const Player& player, Counter counter)
{
    return a.totals[(int)counter] + RunCount(a, player, counter);
}

void AchievementsEndRun(Achievements& a, const Player& player)
{
    if (!a.runOpen) return;
    for (int c = 0; c < (int)Counter::COUNT; c++) a.totals[c] += RunCount(a, player, (Counter)c);
    a.runOpen = false;
    Save(a);
}

// Where achievement i stands, toward its goal. The counted ones also work outside a run.
static int Progress(const Achievements& a, int i, const Run& run, const Player& player, const Abilities& abilities)
{
    const RunTally& tally = player.getTally();
    const Stats stats = player.getStats();
    const Hero hero = player.getCharacter().hero;
    const int seconds = (int)run.time;
    int best = 0, strong = 0;
    for (const AbilitySlot& slot : abilities.slots) {
        if (slot.ability == NO_ABILITY) continue;
        best = std::max(best, slot.level);
        strong += slot.level >= ACH_ARSENAL_LEVEL;
    }
    switch (i) {
        case SWORDSMAN_VETERAN: return hero == Hero::SWORDSMAN ? seconds : 0;
        case WIZARD_VETERAN:    return hero == Hero::WIZARD ? seconds : 0;
        case ARCHER_VETERAN:    return hero == Hero::ARCHER ? seconds : 0;
        case KNIGHT_VETERAN:    return hero == Hero::KNIGHT ? seconds : 0;
        case LAST_NIGHT:        return seconds;
        case SLAYER:            return tally.kills;
        case EXTERMINATOR:      return Total(a, player, Counter::KILLS);
        case WARLORDS_FALL:     return tally.bosses;
        case SILENCE_THE_SUMMONER:           return tally.summoners;
        case ELITE_HUNTER:      return Total(a, player, Counter::ELITES);
        case BLOODTHIRSTY:      return player.getRage();
        case RESONANT:          return hero == Hero::WIZARD ? player.getResonance() : 0; // every hero spends mana, only he resonates
        case SKY_HUNTER:        return Total(a, player, Counter::FLIGHT_KILLS);
        case UNBREAKABLE:       return player.getRetribution();
        case ASCENDED:          return player.getLevel();
        case SPELL_MASTER:      return best;
        case FULL_ARSENAL:      return strong;
        case TREASURE_HUNTER:   return Total(a, player, Counter::CHESTS);
        case UNTOUCHABLE:       return tally.taken <= 0.0f ? seconds : 0;
        case SWORDSMAN_MASTER:  return hero == Hero::SWORDSMAN ? seconds : 0;
        case WIZARD_MASTER:     return hero == Hero::WIZARD ? seconds : 0;
        case ARCHER_MASTER:     return hero == Hero::ARCHER ? seconds : 0;
        case KNIGHT_MASTER:     return hero == Hero::KNIGHT ? seconds : 0;
        case MASSACRE:          return tally.kills;
        case ANNIHILATOR:       return Total(a, player, Counter::KILLS);
        case WARLORD_SLAYER:    return tally.bosses;
        case WITCH_HUNTER:      return Total(a, player, Counter::SUMMONERS);
        case GIANT_SLAYER:      return tally.elites;
        case ASCETIC:           return a.runChests == 0 ? seconds : 0;
        case PURIST:            return tally.manaSpent <= 0.0f ? seconds : 0;
        case TRANSCENDENT:      return player.getLevel();
        case ARCHMAGE:          return best;
        case BULWARK:           return player.getShields();
        case RAZORS_EDGE:       return player.getWhetstones();
        case DEVASTATOR:        return (int)tally.biggestHit;
        case DEVOTED:           return Total(a, player, Counter::RUNS);
        case NIGHT_OWL:         return Total(a, player, Counter::SECONDS) / 60;
        case CLOSE_CALL:        return a.runLow && stats.currentHealth >= stats.maxHealth ? 1 : 0;
        case TIMELESS:          return stats.abilityCooldown <= COOLDOWN_MIN + 0.001f ? 1 : 0; // clamped to the floor exactly, give or take the float
        case COLLECTOR:         return (int)std::count_if(std::begin(a.unlocked), std::end(a.unlocked) - 1, [](const char* day) { return day[0] != '\0'; });
    }
    return 0;
}

static void Unlock(Achievements& a, int i)
{
    const time_t now = time(nullptr);
    tm local = {};
    localtime_s(&local, &now);
    strftime(a.unlocked[i], sizeof a.unlocked[i], "%Y-%m-%d", &local);
    if (a.bannerCount < ACHIEVEMENT_COUNT) a.banners[a.bannerCount++] = i;
    PlaySfx(Sfx::LEVEL_UP);
    Save(a);
}

void AchievementsUpdate(Achievements& a, const Run& run, const Player& player, const Abilities& abilities)
{
    if (!a.runOpen) return;
    a.runSeconds = (int)run.time;
    const Stats stats = player.getStats();
    if (stats.currentHealth > 0.0f && stats.currentHealth < stats.maxHealth * ACH_CLOSE_CALL) a.runLow = true;
    for (int i = 0; i < ACHIEVEMENT_COUNT; i++) { // the Collector last: it sees the unlocks of this frame
        if (!IsUnlocked(a, i) && Progress(a, i, run, player, abilities) >= ACHIEVEMENTS[i].goal) Unlock(a, i);
    }
}

// Drawing, in pixels and seconds
static const int   COLUMNS     = 4;
static const float CARD_HEIGHT = 100.0f;
static const float CARD_GAP    = 8.0f;
static const float BANNER_IN   = 0.3f; // seconds to slide in, and out

static void DrawCard(const Achievements& a, int i, Rectangle box, const Player& player, float time)
{
    const Achievement& ach = ACHIEVEMENTS[i];
    const bool unlocked = IsUnlocked(a, i);
    DrawPanel(box, time);
    if (unlocked) DrawRectangleLinesEx(box, 2.0f, Fade(GOLD, 0.8f));

    const Vector2 icon = { box.x + 34.0f, box.y + 36.0f };
    DrawPixelIcon(icons[i], icon, 2, unlocked ? WHITE : Color{ 70, 70, 80, 255 });
    if (!unlocked) DrawPadlock({ icon.x, icon.y + 6.0f });

    const int x = (int)box.x + 66, width = (int)box.width - 74;
    DrawText(ach.name, x, (int)box.y + 10, 20, unlocked ? GOLD : LIGHTGRAY);
    char text[128];
    snprintf(text, sizeof text, ach.text, ach.shown);
    DrawWrapped(text, (float)x, box.y + 36.0f, (float)width, 15, 17, unlocked ? WHITE : GRAY);

    const int bottom = (int)(box.y + box.height) - 22;
    if (unlocked) {
        DrawText(TextFormat("Unlocked %s", a.unlocked[i]), x, bottom, 14, Color{ 130, 220, 130, 255 });
    }
    else if (ach.counted) { // a bar and its numbers
        const Run none{};
        const Abilities empty{};
        const int done = std::min(ach.goal, Progress(a, i, none, player, empty)); // counters only: no run data needed
        const Rectangle bar = { (float)x, (float)bottom + 2.0f, (float)width - 90.0f, 10.0f };
        DrawRectangleRec(bar, Fade(BLACK, 0.6f));
        DrawRectangleRec({ bar.x, bar.y, bar.width * done / ach.goal, bar.height }, GOLD);
        DrawRectangleLinesEx(bar, 1.0f, Fade(WHITE, 0.5f));
        const char* count = TextFormat("%d / %d", done, ach.goal);
        DrawText(count, x + width - MeasureText(count, 14), bottom, 14, LIGHTGRAY);
    }
}

void DrawAchievements(const Achievements& a, const Player& player, int page, float time)
{
    DrawMenuTitle("ACHIEVEMENTS", 24.0f, 56.0f, GOLD, time, false);
    const int count = (int)std::count_if(std::begin(a.unlocked), std::end(a.unlocked), [](const char* day) { return day[0] != '\0'; });
    const char* score = TextFormat("%d / %d unlocked", count, ACHIEVEMENT_COUNT);
    DrawText(score, GetScreenWidth() - 20 - MeasureText(score, 22), 44, 22, GOLD);

    const float x0 = 20.0f, y0 = 104.0f;
    const float width = (GetScreenWidth() - 2.0f * x0 - (COLUMNS - 1) * CARD_GAP) / COLUMNS;
    const int first = page * ACHIEVEMENTS_PER_PAGE;
    for (int i = first; i < std::min(first + ACHIEVEMENTS_PER_PAGE, ACHIEVEMENT_COUNT); i++) {
        const int k = i - first;
        const Rectangle box = { x0 + (k % COLUMNS) * (width + CARD_GAP), y0 + (k / COLUMNS) * (CARD_HEIGHT + CARD_GAP), width, CARD_HEIGHT };
        DrawCard(a, i, box, player, time);
    }
    DrawText("Esc: back", 20, GetScreenHeight() - 32, 20, LIGHTGRAY);
    const char* pages = TextFormat("< Page %d / %d >", page + 1, ACHIEVEMENT_PAGES);
    DrawText(pages, (GetScreenWidth() - MeasureText(pages, 20)) / 2, GetScreenHeight() - 32, 20, LIGHTGRAY);
}

void DrawAchievementBanner(Achievements& a, float dt)
{
    if (a.bannerCount == 0) return;
    a.bannerTime += dt;
    if (a.bannerTime >= ACH_BANNER_TIME) { // the next one, if any
        std::copy(a.banners + 1, a.banners + a.bannerCount, a.banners);
        a.bannerCount--;
        a.bannerTime = 0.0f;
        if (a.bannerCount == 0) return;
    }

    const int i = a.banners[0];
    const float slide = EaseOutCubic(std::min(a.bannerTime, ACH_BANNER_TIME - a.bannerTime) / BANNER_IN); // in, then out
    const Rectangle box = { (GetScreenWidth() - 480.0f) / 2.0f, -80.0f + slide * 156.0f, 480.0f, 72.0f }; // under the clock
    DrawRectangleRec(box, Color{ 30, 24, 10, 235 });
    DrawRectangleLinesEx(box, 3.0f, GOLD);
    DrawPixelIcon(icons[i], { box.x + 40.0f, box.y + box.height / 2.0f }, 2, WHITE);
    DrawText("Achievement unlocked", (int)box.x + 76, (int)box.y + 10, 18, GOLD);
    DrawShadowedText(ACHIEVEMENTS[i].name, (int)box.x + 76, (int)box.y + 34, 28, WHITE);
}
