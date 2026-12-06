#include "raylib.h"
#include "../include/achievement.hpp"
#include "../include/ability.hpp"
#include "../include/audio.hpp"
#include "../include/background.hpp"
#include "../include/combat.hpp"
#include "../include/config.hpp"
#include "../include/enemy.hpp"
#include "../include/item.hpp"
#include "../include/player.hpp"
#include "../include/run.hpp"
#include "../include/ui.hpp"
#include "../include/upgrade.hpp"
#include "../include/vfx.hpp"
#include "../include/world.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iterator>

static const char* GAME_TITLE = "Last Night";

static const int LAYER_COUNT = 4;

// Speed of the background on the title screen, as if the hero walked
static const float TITLE_SCROLL = 60.0f;

// Longest simulated step: a frozen window must not produce a huge jump
static const float MAX_DT = 0.05f;

static const Vector2 PLAYER_START = { 100.0f, 100.0f };

// Best survival time of each hero, one number per line, next to the executable
static const char* RECORDS_PATH = "records.txt";

static void LoadRecords(float best[CHARACTER_COUNT])
{
    for (int i = 0; i < CHARACTER_COUNT; i++) best[i] = 0.0f;
    if (!FileExists(RECORDS_PATH)) return; // first launch
    char* text = LoadFileText(RECORDS_PATH);
    if (text == nullptr) return;
    const char* p = text;
    for (int i = 0; i < CHARACTER_COUNT; i++) {
        char* end = nullptr;
        float value = strtof(p, &end);
        if (end == p) break; // short or broken file: the other heroes keep no record
        if (std::isfinite(value) && value > 0.0f && value < 1.0e7f) best[i] = value; // the file can be edited by hand
        p = end;
    }
    UnloadFileText(text);
}

static void SaveRecords(const float best[CHARACTER_COUNT])
{
    char text[CHARACTER_COUNT * 16] = "";
    size_t length = 0;
    for (int i = 0; i < CHARACTER_COUNT; i++) length += snprintf(text + length, sizeof text - length, "%.1f\n", best[i]);
    if (!SaveFileText(RECORDS_PATH, text)) TraceLog(LOG_WARNING, "Records not saved");
}

static void DrawTextCentered(const char* text, int y, int fontSize, Color color)
{
    DrawText(text, (GetScreenWidth() - MeasureText(text, fontSize)) / 2, y, fontSize, color);
}

static const char* MADE_BY = "Made by SamiLumine & Claude";
static const char* TITLE_LABELS[] = { "Play", "Codex", "Achievements", "Credits", "Quit" }; // the order of the buttons in main
static const int TITLE_COUNT = (int)std::size(TITLE_LABELS);

static void DrawTitle(float time, int selected)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.45f));
    DrawMenuTitle(GAME_TITLE, 160.0f, 130.0f, GOLD, time, false);
    DrawTextCentered("How long will you last?", 310, 30, Fade(LIGHTGRAY, EaseOutCubic(time - 0.3f)));

    const float width = 320.0f, x = (GetScreenWidth() - width) / 2.0f;
    for (int i = 0; i < TITLE_COUNT; i++) {
        DrawMenuButton({ x, 380.0f + i * 60.0f, width, 52.0f }, TITLE_LABELS[i], i == TITLE_COUNT - 1 ? "Esc" : nullptr, selected == i, i, time - 0.4f); // after the title
    }
    DrawText("Up / Down: choose    Enter: confirm", 20, GetScreenHeight() - 40, 20, GRAY);
    DrawText(MADE_BY, GetScreenWidth() - 20 - MeasureText(MADE_BY, 20), GetScreenHeight() - 40, 20, GRAY);
}

// Every asset comes from someone else; the readme gives the links and what was changed
struct Credit { const char* what; const char* work; const char* author; };
static const Credit CREDITS[] = {
    { "Game", "Last Night", "SamiLumine & Claude (Anthropic)" },
    { "Heroes", "Martial Hero, Wizard Pack, Huntress 2, Hero Knight", "LuizMelo - CC0" },
    { "Monsters", "Monsters Creatures Fantasy, Evil Wizard", "LuizMelo - CC0" },
    { "Bat", "Bat (32x32)", "MoikMellah - CC0" },
    { "Background", "GothicVania Cemetery Pack", "Luis Zuno (ansimuz) - CC0 / CC-BY 3.0" },
    { "Spell effects", "PVFX Foundry", "Pixel VFX Studio (nerijs) - CC0" },
    { "Icons", "RPG Ability Icons Collection", "frosty_rabbid (Wildan R) - CC0" },
    { "Blade Dance sword", "Idylwild's Arsenal", "Idylwild - CC0" },
    { "Archer's wings", "White wing, 32x32", "twiswist - CC0" },
    { "Sound effects", "512 Sound Effects (8-bit style)", "Juhani Junkala (SubspaceAudio) - CC0" },
    { "Music", "5 Chiptunes (Action)", "Juhani Junkala (SubspaceAudio) - CC0" },
    { "Engine", "raylib", "Ramon Santamaria (raysan5) - zlib license" },
};

// Two columns of credits, in a panel
static void DrawCredits(float time)
{
    DrawMenuTitle("CREDITS", 24.0f, 56.0f, GOLD, time, false);
    const Rectangle panel = { 40.0f, 110.0f, GetScreenWidth() - 80.0f, 520.0f };
    DrawPanel(panel, time);
    const int perColumn = ((int)std::size(CREDITS) + 1) / 2;
    const float columnWidth = (panel.width - 60.0f) / 2.0f;
    for (int i = 0; i < (int)std::size(CREDITS); i++) {
        const int x = (int)(panel.x + 30.0f + (i / perColumn) * (columnWidth + 20.0f));
        const int y = (int)(panel.y + 24.0f + (i % perColumn) * 82.0f);
        DrawText(CREDITS[i].what, x, y, 22, GOLD);
        DrawText(CREDITS[i].work, x, y + 26, 18, WHITE);
        DrawText(CREDITS[i].author, x, y + 48, 16, LIGHTGRAY);
    }
    DrawTextCentered("Thank you to every artist who shares their work.", (int)(panel.y + panel.height) + 20, 20, LIGHTGRAY);
    DrawText("Esc: back", 20, GetScreenHeight() - 32, 20, LIGHTGRAY);
}

static const char* MENU_LABELS[] = { "Resume", "Codex", "Achievements", "Restart", "Change hero", "Quit" }; // the order of the buttons in main
static const char* MENU_KEYS[]   = { "Esc", nullptr, nullptr, "R", "C", "Q" };
static const int MENU_COUNT = (int)std::size(MENU_LABELS);
static const int GAME_OVER_FIRST = 3; // the game over keeps the last three

// Buttons and volume on the left, the run so far on the right
static void DrawPauseMenu(const Player& player, const Run& run, const Abilities& abilities, const Texture2D& heroTexture, int volume, bool muted, int selected, float time)
{
    DrawMenuTitle("PAUSE", 72.0f, 72.0f, WHITE, time, false); // under the clock
    const Rectangle left = { 110.0f, 172.0f, 400.0f, 470.0f };
    const Rectangle right = { 540.0f, 172.0f, 630.0f, 470.0f };
    DrawPanel(left, time);
    DrawPanel(right, time);

    for (int i = 0; i < MENU_COUNT; i++) DrawMenuButton({ left.x + 24.0f, left.y + 20.0f + i * 58.0f, left.width - 48.0f, 50.0f }, MENU_LABELS[i], MENU_KEYS[i], selected == i, i, time);

    const int vx = (int)left.x + 24, vy = (int)left.y + 372;
    DrawText("Volume", vx, vy, 22, LIGHTGRAY);
    const char* level = muted ? "Muted" : TextFormat("%d%%", volume * 10);
    DrawText(level, (int)(left.x + left.width) - 24 - MeasureText(level, 22), vy, 22, muted ? RED : WHITE);
    DrawVolumeBar({ left.x + 24.0f, (float)vy + 32.0f, left.width - 48.0f, 22.0f }, volume, muted);
    DrawText(muted ? "Left / Right: volume    M: sound on" : "Left / Right: volume    M: mute", vx, vy + 66, 18, GRAY);

    // The hero, where the run stands, and what it has gathered
    const Character& hero = player.getCharacter();
    const int rx = (int)right.x, ry = (int)right.y;
    DrawCharacterIdle(hero, heroTexture, { right.x + 90.0f, right.y + 190.0f }, 1.0f);
    DrawText(hero.name, rx + 190, ry + 20, 32, WHITE);
    DrawText(hero.className, rx + 190, ry + 56, 20, LIGHTGRAY);
    char clock[16];
    FormatTime(clock, sizeof clock, run.time);
    DrawText(TextFormat("Level %d", player.getLevel()), rx + 190, ry + 84, 24, GOLD);
    DrawText(TextFormat("%s    %d kills", clock, player.getTally().kills), rx + 330, ry + 86, 22, WHITE);
    DrawPassiveIcon(hero.passive, { right.x + 190.0f, right.y + 124.0f });
    DrawText(hero.passiveName, rx + 250, ry + 138, 22, GOLD);
    DrawRectangle(rx + 24, ry + 200, (int)right.width - 48, 1, Fade(WHITE, 0.3f));

    const char* rows[] = { "Spells", "Upgrades", "Items" };
    for (int i = 0; i < 3; i++) {
        const float rowY = right.y + 222.0f + i * 72.0f;
        DrawText(rows[i], rx + 24, (int)rowY + 14, 22, LIGHTGRAY);
        const Vector2 corner = { right.x + 160.0f, rowY };
        bool any = i == 0 ? DrawLearnedAbilities(abilities, corner) : i == 1 ? DrawTakenUpgrades(run, corner) : DrawKeptItems(player, corner);
        if (!any) DrawText("None yet", (int)corner.x, (int)rowY + 16, 20, GRAY);
    }
}

// Restart, Change hero and Quit, side by side under the recap
static void DrawGameOverButtons(float y, int selected, float time)
{
    const float width = 290.0f, gap = 20.0f;
    const float x = (GetScreenWidth() - 3.0f * width - 2.0f * gap) / 2.0f;
    for (int i = 0; i < 3; i++) DrawMenuButton({ x + i * (width + gap), y, width, 54.0f }, MENU_LABELS[i + GAME_OVER_FIRST], MENU_KEYS[i + GAME_OVER_FIRST], selected == i, i, time);
}

// One hero at a time: the passive on the left, the spells on the right, all numbers read from the code
static void DrawCodex(int selected, const Texture2D textures[CHARACTER_COUNT], float time)
{
    DrawMenuTitle("CODEX", 24.0f, 56.0f, GOLD, time, false);
    const float tabWidth = 220.0f, tabGap = 12.0f;
    const float tabsX = (GetScreenWidth() - CHARACTER_COUNT * tabWidth - (CHARACTER_COUNT - 1) * tabGap) / 2.0f;
    for (int i = 0; i < CHARACTER_COUNT; i++) {
        DrawMenuButton({ tabsX + i * (tabWidth + tabGap), 92.0f, tabWidth, 44.0f }, CHARACTERS[i].name, TextFormat("%d", i + 1), selected == i, i, time);
    }

    const Rectangle left = { 20.0f, 150.0f, 400.0f, 530.0f };
    const Rectangle right = { 440.0f, 150.0f, 820.0f, 530.0f };
    DrawPanel(left, time);
    DrawPanel(right, time);

    const Character& hero = CHARACTERS[selected];
    const Stats& base = hero.base;
    const int lx = (int)left.x, ly = (int)left.y;
    DrawCharacterIdle(hero, textures[selected], { left.x + 85.0f, left.y + 180.0f }, 1.0f);
    DrawText(hero.name, lx + 170, ly + 24, 32, WHITE);
    DrawText(hero.className, lx + 170, ly + 60, 20, LIGHTGRAY);
    DrawText(TextFormat("Max dodge %.0f%%", base.dodgeMax * 100.0f), lx + 170, ly + 96, 16, LIGHTGRAY);
    DrawText(TextFormat("Max crit chance %.0f%%", base.critChanceMax * 100.0f), lx + 170, ly + 116, 16, LIGHTGRAY);
    const char* critDamage = base.critDamageMax >= 10.0f ? "no limit" : TextFormat("%.0f%%", base.critDamageMax * 100.0f); // the archer's has none
    DrawText(TextFormat("Max crit damage %s", critDamage), lx + 170, ly + 136, 16, LIGHTGRAY);

    DrawPassiveIcon(hero.passive, { left.x + 16.0f, left.y + 196.0f });
    DrawText(hero.passiveName, lx + 76, ly + 208, 24, GOLD);
    DrawRectangle(lx + 16, ly + 252, (int)left.width - 32, 1, Fade(WHITE, 0.3f));
    char passive[1024];
    PassiveDetails(hero, passive, sizeof passive);
    const float textWidth = left.width - 40.0f, room = left.height - 280.0f;
    const int size = DrawWrapped(passive, 0.0f, 0.0f, textWidth, 18, 21, WHITE, false) * 21.0f > room ? 16 : 18; // a long passive shrinks to fit
    DrawWrapped(passive, left.x + 20.0f, left.y + 266.0f, textWidth, size, size + 3, WHITE);

    DrawAbilityCodex(hero.hero, { right.x + 16.0f, right.y + 16.0f, right.width - 32.0f, right.height - 32.0f });

    DrawText("Left / Right or 1 to 4: hero    Esc: back", 20, GetScreenHeight() - 32, 20, LIGHTGRAY);
    const char* note = "Damage: share of the attack damage. Toughness: max health / (1 - armor).";
    DrawText(note, GetScreenWidth() - 20 - MeasureText(note, 16), GetScreenHeight() - 30, 16, GRAY);
}

// Same size and row as the ability slots, just left of them
static void DrawSprintHud(const Player& player, const Texture2D& icon)
{
    const float size = 64.0f;
    const float slots = ABILITY_SLOTS * size + (ABILITY_SLOTS - 1) * 10.0f;
    const Rectangle box = { (GetScreenWidth() - slots) / 2.0f - 20.0f - size, GetScreenHeight() - size - 14.0f, size, size };
    const bool ready = player.getSprintCooldown() <= 0.0f;
    const Color color = player.isSprinting() ? GOLD : (ready ? WHITE : GRAY);

    DrawRectangleRec(box, Fade(BLACK, 0.6f));
    DrawPixelIcon(icon, { box.x + size / 2.0f, box.y + 27.0f }, 2, color); // as the ability icons
    DrawText("Sprint", (int)(box.x + (size - MeasureText("Sprint", 10)) / 2.0f), (int)box.y + 52, 10, WHITE);

    float ratio = player.getSprintCooldown() / player.SprintCooldownTotal();
    DrawRectangleRec({ box.x, box.y, size, size * std::min(1.0f, ratio) }, Fade(BLACK, 0.7f));
    DrawRectangleLinesEx(box, 2.0f, WHITE);
    DrawShadowedText("Shift", (int)box.x + 4, (int)box.y + 2, 12, GOLD);
}

// Next chest or level when there is one waiting, else back to the game
static void Resume(Run& run, const Player& player, const Abilities& abilities, Combat& combat)
{
    if (combat.chestsFound > 0) {
        combat.chestsFound--;
        RollItems(run);
        run.phase = RunPhase::CHEST;
        PlaySfx(Sfx::LEVEL_UP);
    }
    else if (player.CanLevelUp()) {
        RollUpgrades(run, player.getStats(), HasAbility(abilities));
        run.phase = RunPhase::LEVEL_UP;
        PlaySfx(Sfx::LEVEL_UP);
    }
    else {
        run.phase = RunPhase::PLAYING;
    }
}

int main()
{
    // Assets are copied next to the executable
    ChangeDirectory(GetApplicationDirectory());

    InitWindow(1280, 720, GAME_TITLE);
    Image icon = LoadImage("assets/icon.png"); // the red moon, also in the title bar and taskbar
    SetWindowIcon(icon);
    UnloadImage(icon);
    SetTargetFPS(60);
    InitAudioDevice();
    AudioLoad();

    ParallaxLayer layers[LAYER_COUNT];
    BackgroundLoad(layers, LAYER_COUNT);

    World world;
    InitWorld(world);

    Texture2D characterTextures[CHARACTER_COUNT];
    for (int i = 0; i < CHARACTER_COUNT; i++) characterTextures[i] = LoadTexture(CHARACTERS[i].sprite->path);
    Texture2D arrowTexture = LoadTexture("assets/sprite-sheets/arrow.png");
    Texture2D enemyTextures[ENEMY_TYPE_COUNT];
    for (int i = 0; i < ENEMY_TYPE_COUNT; i++) enemyTextures[i] = LoadTexture(ENEMY_TYPES[i].sprite);
    VfxLoad();
    AbilityIconsLoad();
    PassiveIconsLoad();
    UpgradeIconsLoad();
    ItemIconsLoad();
    Texture2D sprintIcon = LoadIcon("sprint");
    AchievementIconsLoad();

    float best[CHARACTER_COUNT];
    LoadRecords(best);
    Achievements achievements;
    AchievementsLoad(achievements);

    int chosen = 0;
    Player player(CHARACTERS[chosen], PLAYER_START, {0.0f, 0.0f}, characterTextures[chosen], CHARACTERS[chosen].base);

    Run run;
    EnemyPool enemies;
    Combat combat;
    Abilities abilities;
    HudFx hud;

    // Animation clocks of the interface, in seconds
    RunPhase shownPhase = run.phase;
    float phaseTime = 0.0f;   // since the current screen opened
    float overlayTime = 0.0f; // since the game was last left for a menu: chained menus keep the screen dark
    float runTime = 0.0f;     // since the run started, for its fade from black

    int volume = 10;    // master volume in tenths, set with the arrows in the pause menu
    int menuIndex = 0;  // the highlighted button or hero card of the current screen
    RunPhase codexReturn = RunPhase::TITLE; // the screen the codex or the achievements were opened from
    bool muted = false; // M keeps the volume for when the sound comes back

    MusicStart(Track::TITLE);
    SetExitKey(KEY_NULL); // Esc pauses the run, goes back, and quits from the title screen
    bool quit = false;
    while (!quit && !WindowShouldClose())
    {
        float dt = std::min(GetFrameTime(), MAX_DT);
        MusicUpdate();

        if (IsKeyPressed(KEY_F1)) showDebug = !showDebug;
        // Physical keys, as the ability slots: M on an AZERTY keyboard
        if (IsKeyPressed(KEY_SEMICOLON)) muted = !muted;
        const RunPhase screen = run.phase; // a key acts on the screen it was pressed on, not on the one it opens
        const bool paused = screen == RunPhase::PAUSED;
        const bool deathShown = screen == RunPhase::GAME_OVER && run.deathTime >= PLAYER_DEATH_TIME;
        if (paused) {
            if (IsKeyPressed(KEY_LEFT)) volume = std::max(0, volume - 1);
            if (IsKeyPressed(KEY_RIGHT)) volume = std::min(10, volume + 1);
        }
        SetMasterVolume(muted ? 0.0f : volume / 10.0f);

        // The buttons, taken with Enter; each keeps its own key too. Title: Play, Codex, Achievements, Quit. Pause: MENU_LABELS. Game over: the last three.
        int button = -1;
        if (screen == RunPhase::TITLE) button = MenuNavigate(menuIndex, TITLE_COUNT, false);
        if (paused) button = MenuNavigate(menuIndex, MENU_COUNT, false);
        if (deathShown) button = MenuNavigate(menuIndex, 3, true) + GAME_OVER_FIRST; // as in the pause menu, without Resume, Codex and Achievements
        if (deathShown && button == GAME_OVER_FIRST - 1) button = -1;
        if (screen == RunPhase::CODEX) {
            MenuNavigate(menuIndex, CHARACTER_COUNT, true);
            for (int i = 0; i < CHARACTER_COUNT; i++) {
                if (IsKeyPressed(KEY_ONE + i)) menuIndex = i;
            }
        }
        if (screen == RunPhase::ACHIEVEMENTS) MenuNavigate(menuIndex, ACHIEVEMENT_PAGES, true); // menuIndex: the page shown

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (screen == RunPhase::PLAYING) { run.phase = RunPhase::PAUSED; MusicPause(true); }
            else if (paused) { run.phase = RunPhase::PLAYING; MusicPause(false); }
            else if (screen == RunPhase::SELECT) run.phase = RunPhase::TITLE;
            else if (screen == RunPhase::CODEX || screen == RunPhase::ACHIEVEMENTS || screen == RunPhase::CREDITS) run.phase = codexReturn;
            else if (screen == RunPhase::TITLE) quit = true;
        }
        else if (screen == RunPhase::TITLE && button == 0) {
            PlaySfx(Sfx::SELECT);
            run.phase = RunPhase::SELECT;
        }
        else if ((screen == RunPhase::TITLE || paused) && button == 1) {
            PlaySfx(Sfx::SELECT);
            codexReturn = screen;
            run.phase = RunPhase::CODEX;
        }
        else if ((screen == RunPhase::TITLE || paused) && button == 2) {
            PlaySfx(Sfx::SELECT);
            codexReturn = screen;
            run.phase = RunPhase::ACHIEVEMENTS;
        }
        else if (screen == RunPhase::TITLE && button == 3) {
            PlaySfx(Sfx::SELECT);
            codexReturn = screen;
            run.phase = RunPhase::CREDITS;
        }
        else if ((screen == RunPhase::TITLE && button == 4) || ((paused || deathShown) && (button == 5 || IsKeyPressed(KEY_A)))) quit = true; // Q on an AZERTY keyboard
        else if (paused && button == 0) { run.phase = RunPhase::PLAYING; MusicPause(false); }

        if ((deathShown || paused) && (button == 4 || IsKeyPressed(KEY_C))) {
            run.phase = RunPhase::SELECT;
            MusicStart(Track::TITLE);
        }

        int start = -1; // character of the run to start
        if ((deathShown || paused) && (button == 3 || IsKeyPressed(KEY_R))) start = chosen;
        if (screen == RunPhase::SELECT) {
            for (int i = 0; i < CHARACTER_COUNT; i++) {
                if (IsKeyPressed(KEY_ONE + i)) start = i;
            }
            int picked = MenuNavigate(menuIndex, CHARACTER_COUNT, true);
            if (picked >= 0) start = picked;
        }

        if (start >= 0) {
            PlaySfx(Sfx::SELECT);
            MusicStart(Track::LEVEL1);
            AchievementsEndRun(achievements, player); // the run left, if any, before its tally is cleared
            AchievementsStartRun(achievements);
            chosen = start;
            run = Run{};
            run.phase = RunPhase::PLAYING;
            player.Reset(CHARACTERS[chosen], characterTextures[chosen], PLAYER_START);
            enemies = EnemyPool{};
            combat = Combat{};
            abilities = Abilities{};
            hud = HudFx{};
            runTime = 0.0f;
            LearnStartingAbility(abilities, CHARACTERS[chosen].hero);
            for (ParallaxLayer& layer : layers) layer.offsetX = 0.0f;
        }
        else if (run.phase == RunPhase::LEVEL_UP) {
            for (int i = 0; i < UPGRADE_CHOICES; i++) {
                if (!IsKeyPressed(KEY_ONE + i)) continue;

                PlaySfx(Sfx::SELECT);
                player.LevelUp(ApplyUpgrade(run.choices[i], player.getStats()));
                run.taken[run.choices[i]]++;
                ShowToast(TextFormat("%s %d", UpgradeLabel(run.choices[i]), run.taken[run.choices[i]]), GOLD);

                if (player.getLevel() % ABILITY_LEVELS == 0) {
                    RollAbilities(run, player.getCharacter().hero);
                    run.phase = RunPhase::ABILITY;
                }
                else {
                    Resume(run, player, abilities, combat);
                }
                break;
            }
        }
        else if (run.phase == RunPhase::ABILITY) {
            for (int i = 0; i < UPGRADE_CHOICES; i++) {
                if (!IsKeyPressed(KEY_ONE + i)) continue;

                PlaySfx(Sfx::SELECT);
                ShowToast(AbilityName(run.choices[i]), VIOLET);
                if (LearnAbility(abilities, run.choices[i])) {
                    Resume(run, player, abilities, combat);
                }
                else {
                    run.pendingAbility = run.choices[i];
                    run.phase = RunPhase::REPLACE;
                }
                break;
            }
        }
        else if (run.phase == RunPhase::REPLACE) {
            for (int i = 0; i < ABILITY_SLOTS; i++) {
                if (!IsKeyPressed(KEY_ONE + i)) continue;

                PlaySfx(Sfx::SELECT);
                ReplaceAbility(abilities, i, run.pendingAbility);
                Resume(run, player, abilities, combat);
                break;
            }
            if (IsKeyPressed(KEY_FOUR)) run.phase = RunPhase::ABILITY;
        }
        else if (run.phase == RunPhase::CHEST) {
            for (int i = 0; i < UPGRADE_CHOICES; i++) {
                if (!IsKeyPressed(KEY_ONE + i)) continue;

                PlaySfx(Sfx::SELECT);
                ShowToast(ItemName((Item)run.choices[i]), ORANGE);
                ApplyItem((Item)run.choices[i], combat, enemies, player);
                achievements.runChests++;
                Resume(run, player, abilities, combat);
                break;
            }
        }
        else if (run.phase == RunPhase::PLAYING) {
            float before = run.time;
            run.time += dt;
            if (before < MUSIC_LEVEL2_TIME && run.time >= MUSIC_LEVEL2_TIME) MusicCrossfade(Track::LEVEL2);
            if (before < MUSIC_LEVEL3_TIME && run.time >= MUSIC_LEVEL3_TIME) MusicCrossfade(Track::LEVEL3);

            player.Update(world, dt);

            BackgroundUpdate(layers, LAYER_COUNT, player.getVelocity().x, dt);

            EnemiesUpdate(enemies, player, world, run.time, dt);

            AbilitiesUpdate(abilities, combat, enemies, player, dt);

            CombatUpdate(combat, enemies, player, world, !AbilityHoldsAttack(abilities), dt);

            if (!player.isAlive()) {
                run.phase = RunPhase::GAME_OVER;
                MusicStart(Track::ENDING);
                if (run.time > best[chosen]) { // only a death counts: an abandoned run is no record
                    best[chosen] = run.time;
                    run.record = true;
                    SaveRecords(best);
                }
                AchievementsUpdate(achievements, run, player, abilities); // what the last frame reached
                AchievementsEndRun(achievements, player);
            }
            else if (combat.chestsFound > 0 || player.CanLevelUp()) {
                Resume(run, player, abilities, combat);
            }
        }
        else if (run.phase == RunPhase::TITLE) {
            BackgroundUpdate(layers, LAYER_COUNT, TITLE_SCROLL, dt);
        }
        else if (run.phase == RunPhase::GAME_OVER) {
            run.deathTime += dt;
            player.AnimateDeath(world, dt);
        }

        AchievementsUpdate(achievements, run, player, abilities);

        if (run.phase != shownPhase) {
            if (shownPhase == RunPhase::PLAYING) overlayTime = 0.0f;
            const int back = shownPhase == RunPhase::CODEX ? 1 : shownPhase == RunPhase::ACHIEVEMENTS ? 2 : shownPhase == RunPhase::CREDITS ? 3 : 0; // the button that opened it
            shownPhase = run.phase;
            phaseTime = 0.0f;
            if (run.phase == RunPhase::SELECT || run.phase == RunPhase::CODEX) menuIndex = chosen; // the hero of the last run stays highlighted
            else if (run.phase == RunPhase::ACHIEVEMENTS) menuIndex = 0; // the first page
            else menuIndex = back; // back on the button that opened the screen
        }
        const float frameTime = GetFrameTime(); // the menus animate while the game is frozen
        phaseTime += frameTime;
        overlayTime += frameTime;
        runTime += frameTime;
        HudUpdate(hud, player, frameTime);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BackgroundDraw(layers, LAYER_COUNT);

        if (run.phase == RunPhase::TITLE) DrawTitle(phaseTime, menuIndex);
        else if (!((run.phase == RunPhase::CODEX || run.phase == RunPhase::ACHIEVEMENTS || run.phase == RunPhase::CREDITS) && codexReturn == RunPhase::TITLE)) { // no run behind a screen opened from the title
            // Follow the player horizontally
            float halfWidth = GetScreenWidth() / 2.0f;
            Rectangle playerHitbox = player.getHitbox();
            Camera2D camera = {};
            camera.offset = { halfWidth, 0.0f };
            camera.target = { playerHitbox.x + playerHitbox.width / 2.0f, 0.0f };
            camera.zoom = 1.0f;
            world.ground.x = camera.target.x - halfWidth;

            BeginMode2D(camera);
            AbilitiesDrawBehind(abilities, player);
            player.Draw();
            Rectangle box = player.getHitbox();
            DrawLevelBurst(hud, { box.x + box.width / 2.0f, box.y + box.height / 2.0f });
            EnemiesDraw(enemies, enemyTextures, camera.target.x, run.time);
            AbilitiesDraw(abilities, player);
            CombatDraw(combat, arrowTexture);

            if (showDebug) DrawRectangleLinesEx(world.ground, 1.0f, BLUE);
            EndMode2D();

            char clock[16]; // own buffer: TextFormat recycles its few buffers before the game over text
            FormatTime(clock, sizeof clock, run.time);
            if (combat.flash > 0.0f) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(WHITE, 0.6f * combat.flash / BOMB_FLASH_TIME));

            if (run.phase != RunPhase::SELECT && run.phase != RunPhase::CODEX && run.phase != RunPhase::ACHIEVEMENTS && run.phase != RunPhase::CREDITS) { // no run yet: the HUD would show the previous hero; the codex and the achievements cover the screen
                DrawHealthBar(hud, player.getStats(), player.getBarrier());
                DrawXpBar(hud, player);
                DrawPassive(player.getCharacter(), player.getPassiveStacks());
                DrawTakenUpgrades(run);
                AbilitiesDrawHud(abilities, player);
                DrawSprintHud(player, sprintIcon);
                DrawBossHud(enemies);
                DrawTextCentered(clock, 20, 40, WHITE);
                const char* kills = TextFormat("%d kills", player.getTally().kills);
                DrawText(kills, (GetScreenWidth() + MeasureText(clock, 40)) / 2 + 24, 32, 20, LIGHTGRAY);
            }

            bool menu = run.phase == RunPhase::LEVEL_UP || run.phase == RunPhase::SELECT || run.phase == RunPhase::ABILITY || run.phase == RunPhase::REPLACE || run.phase == RunPhase::CHEST;
            if (menu) DrawBackdrop(overlayTime);
            if (run.phase == RunPhase::LEVEL_UP) DrawUpgradeMenu(run, player.getStats(), player.getCharacter().base, player.getCharacter().canRegen, phaseTime);
            if (run.phase == RunPhase::SELECT) DrawCharacterSelect(characterTextures, best, menuIndex, phaseTime);
            if (run.phase == RunPhase::ABILITY) DrawAbilityMenu(run, abilities, phaseTime);
            if (run.phase == RunPhase::REPLACE) DrawReplaceMenu(run, abilities, phaseTime);
            if (run.phase == RunPhase::CHEST) DrawItemMenu(run, player, phaseTime);

            // Stats help choosing: always shown during a choice, else while TAB is held
            bool choosing = run.phase == RunPhase::LEVEL_UP || run.phase == RunPhase::ABILITY || run.phase == RunPhase::REPLACE;
            if (choosing || (run.phase == RunPhase::PLAYING && IsKeyDown(KEY_TAB))) DrawStatsPanel(player.getCharacter(), player.getStats(), player.getPassiveStacks());

            if (run.phase == RunPhase::GAME_OVER) {
                // The screen darkens while the hero falls, the text comes once the body lies still
                float shown = std::min(1.0f, run.deathTime / PLAYER_DEATH_TIME);
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f * shown));
                if (shown >= 1.0f) {
                    const float since = run.deathTime - PLAYER_DEATH_TIME;
                    DrawMenuTitle("GAME OVER", 100.0f, 80.0f, RED, since, false);
                    DrawTextCentered(TextFormat("Survived %s", clock), 200, 40, WHITE);
                    char record[16];
                    FormatTime(record, sizeof record, best[chosen]);
                    if (run.record) DrawTextCentered("New record!", 250, 30, GOLD);
                    else DrawTextCentered(TextFormat("Best %s", record), 250, 30, LIGHTGRAY);
                    float bottom = DrawRunRecap(player.getTally(), run.time, 320.0f, since);
                    DrawGameOverButtons(bottom + 24.0f, menuIndex, since - 0.3f); // after the recap
                }
            }
        }

        if (run.phase == RunPhase::PAUSED) {
            DrawBackdrop(overlayTime);
            DrawPauseMenu(player, run, abilities, characterTextures[chosen], volume, muted, menuIndex, phaseTime);
        }
        else if (run.phase == RunPhase::CODEX) {
            DrawBackdrop(codexReturn == RunPhase::TITLE ? phaseTime : overlayTime);
            DrawCodex(menuIndex, characterTextures, phaseTime);
        }
        else if (run.phase == RunPhase::ACHIEVEMENTS) {
            DrawBackdrop(codexReturn == RunPhase::TITLE ? phaseTime : overlayTime);
            DrawAchievements(achievements, player, menuIndex, phaseTime);
        }
        else if (run.phase == RunPhase::CREDITS) {
            DrawBackdrop(phaseTime);
            DrawCredits(phaseTime);
        }
        else if (muted) {
            DrawText("Muted (M)", GetScreenWidth() - MeasureText("Muted (M)", 20) - 20, 20, 20, LIGHTGRAY);
        }
        if (run.phase == RunPhase::SELECT) DrawText("Esc: back", 20, GetScreenHeight() - 40, 20, LIGHTGRAY);
        DrawToasts(frameTime);
        DrawAchievementBanner(achievements, frameTime);

        // Fades from black: the game at launch, each run at its start
        const float FADE_IN = 0.5f;
        float black = run.phase == RunPhase::TITLE ? (float)GetTime() : runTime;
        if (black < FADE_IN && run.phase != RunPhase::SELECT) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 1.0f - EaseOutCubic(black / FADE_IN)));

        EndDrawing();
    }

    AchievementsEndRun(achievements, player); // a run left by closing the game still counts
    AchievementIconsUnload();
    for (Texture2D texture : characterTextures) UnloadTexture(texture);
    for (Texture2D texture : enemyTextures) UnloadTexture(texture);
    UnloadTexture(arrowTexture);
    VfxUnload();
    AbilityIconsUnload();
    PassiveIconsUnload();
    UpgradeIconsUnload();
    ItemIconsUnload();
    UnloadTexture(sprintIcon);
    BackgroundUnload(layers, LAYER_COUNT);
    AudioUnload();

    CloseAudioDevice();
    CloseWindow();
    return 0;
}