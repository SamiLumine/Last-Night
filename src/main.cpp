#include "raylib.h"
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

static void DrawTitle(float time)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.45f));
    DrawMenuTitle(GAME_TITLE, 190.0f, 130.0f, GOLD, time, false);
    DrawTextCentered("How long will you last?", 340, 30, Fade(LIGHTGRAY, EaseOutCubic(time - 0.3f)));
    if (time > 0.6f) DrawTextCentered("Press Enter", 470, 40, Fade(WHITE, 0.55f + 0.45f * sinf(time * 4.0f))); // breathes
    DrawText("Esc: quit", 20, GetScreenHeight() - 40, 20, LIGHTGRAY);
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

    float best[CHARACTER_COUNT];
    LoadRecords(best);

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
        if (run.phase == RunPhase::PAUSED) {
            if (IsKeyPressed(KEY_LEFT)) volume = std::max(0, volume - 1);
            if (IsKeyPressed(KEY_RIGHT)) volume = std::min(10, volume + 1);
        }
        SetMasterVolume(muted ? 0.0f : volume / 10.0f);

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (run.phase == RunPhase::PLAYING) { run.phase = RunPhase::PAUSED; MusicPause(true); }
            else if (run.phase == RunPhase::PAUSED) { run.phase = RunPhase::PLAYING; MusicPause(false); }
            else if (run.phase == RunPhase::SELECT) run.phase = RunPhase::TITLE;
            else if (run.phase == RunPhase::TITLE) quit = true;
        }
        else if (run.phase == RunPhase::TITLE && IsKeyPressed(KEY_ENTER)) {
            PlaySfx(Sfx::SELECT);
            run.phase = RunPhase::SELECT;
        }
        bool paused = run.phase == RunPhase::PAUSED;
        if (paused && IsKeyPressed(KEY_A)) quit = true; // Q on an AZERTY keyboard

        bool deathShown = run.phase == RunPhase::GAME_OVER && run.deathTime >= PLAYER_DEATH_TIME;
        if ((deathShown || paused) && IsKeyPressed(KEY_C)) {
            run.phase = RunPhase::SELECT;
            MusicStart(Track::TITLE);
        }

        int start = -1; // character of the run to start
        if ((deathShown || paused) && IsKeyPressed(KEY_R)) start = chosen;
        if (run.phase == RunPhase::SELECT) {
            for (int i = 0; i < CHARACTER_COUNT; i++) {
                if (IsKeyPressed(KEY_ONE + i)) start = i;
            }
        }

        if (start >= 0) {
            PlaySfx(Sfx::SELECT);
            MusicStart(Track::LEVEL1);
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

        if (run.phase != shownPhase) {
            if (shownPhase == RunPhase::PLAYING) overlayTime = 0.0f;
            shownPhase = run.phase;
            phaseTime = 0.0f;
        }
        const float frameTime = GetFrameTime(); // the menus animate while the game is frozen
        phaseTime += frameTime;
        overlayTime += frameTime;
        runTime += frameTime;
        HudUpdate(hud, player, frameTime);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BackgroundDraw(layers, LAYER_COUNT);

        if (run.phase == RunPhase::TITLE) DrawTitle(phaseTime);
        else {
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

            if (run.phase != RunPhase::SELECT) { // no run yet: the HUD would show the previous hero
                DrawHealthBar(hud, player.getStats(), player.getBarrier());
                DrawXpBar(hud, player);
                DrawPassive(player.getCharacter(), player.getPassiveStacks());
                DrawTakenUpgrades(run);
                AbilitiesDrawHud(abilities, player.getStats());
                DrawSprintHud(player, sprintIcon);
                DrawBossHud(enemies);
                DrawTextCentered(clock, 20, 40, WHITE);
                const char* kills = TextFormat("%d kills", player.getTally().kills);
                DrawText(kills, (GetScreenWidth() + MeasureText(clock, 40)) / 2 + 24, 32, 20, LIGHTGRAY);
            }

            bool menu = run.phase == RunPhase::LEVEL_UP || run.phase == RunPhase::SELECT || run.phase == RunPhase::ABILITY || run.phase == RunPhase::REPLACE || run.phase == RunPhase::CHEST;
            if (menu) DrawBackdrop(overlayTime);
            if (run.phase == RunPhase::LEVEL_UP) DrawUpgradeMenu(run, player.getStats(), player.getCharacter().base, player.getCharacter().canRegen, phaseTime);
            if (run.phase == RunPhase::SELECT) DrawCharacterSelect(characterTextures, best, phaseTime);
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
                    DrawTextCentered("Press R to restart, C to change hero", (int)bottom + 30, 30, WHITE);
                }
            }
        }

        if (run.phase == RunPhase::PAUSED) {
            DrawBackdrop(overlayTime);
            DrawMenuTitle("PAUSE", 240.0f, 80.0f, WHITE, phaseTime, false);
            DrawTextCentered("Esc: resume    R: restart    C: change hero    Q: quit", 350, 30, WHITE);
            DrawTextCentered(TextFormat("Left / Right: volume %d%%    %s", volume * 10, muted ? "M: sound on" : "M: mute"), 400, 30, LIGHTGRAY);
        }
        else if (muted) {
            DrawText("Muted (M)", GetScreenWidth() - MeasureText("Muted (M)", 20) - 20, 20, 20, LIGHTGRAY);
        }
        if (run.phase == RunPhase::SELECT) DrawText("Esc: back", 20, GetScreenHeight() - 40, 20, LIGHTGRAY);
        DrawToasts(frameTime);

        // Fades from black: the game at launch, each run at its start
        const float FADE_IN = 0.5f;
        float black = run.phase == RunPhase::TITLE ? (float)GetTime() : runTime;
        if (black < FADE_IN && run.phase != RunPhase::SELECT) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 1.0f - EaseOutCubic(black / FADE_IN)));

        EndDrawing();
    }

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