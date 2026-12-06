#pragma once

#include "raylib.h"
#include "player.hpp"

// Interface animation: menus open with a fade, a popping title and cards sliding in one after the other.
// time: seconds since the menu opened.

float EaseOutCubic(float t); // 0 to 1, fast then slow
float EaseOutBack(float t);  // 0 to 1, overshoots a little before settling

void DrawBackdrop(float time); // dims the game behind a menu, fading in
void DrawShadowedText(const char* text, int x, int y, int size, Color color); // readable over pictures
// Centered on the screen at y. rays: golden rays turning behind it, for a reward.
void DrawMenuTitle(const char* text, float y, float size, Color color, float time, bool rays);
// Moves card index of a menu along its intro. False while it has not appeared yet.
bool CardIntro(Rectangle& box, int index, float time);
void DrawCardShine(Rectangle box, int index, float time); // a white flash fading as the card lands, drawn over it
void DrawPadlock(Vector2 center); // what is still locked: an empty ability slot, an achievement

// Pixel art icons of assets/icons/, 24x24 pixels. Only whole scales keep their pixels sharp.
Texture2D LoadIcon(const char* name);
void DrawPixelIcon(const Texture2D& icon, Vector2 center, int scale, Color tint);
void DrawIconCount(int count, Vector2 corner); // a level or a count on a dark patch, its bottom right at corner: some icons are light

// Menus driven by the keyboard: a highlighted button moves with the arrows, Enter takes it; each button keeps its own key.
// Up and Down (Left and Right if horizontal) move the highlight. Returns the button taken with Enter, else -1.
int MenuNavigate(int& selected, int count, bool horizontal);
// key: its shortcut, written on the right, or nullptr. index: its place in the intro, sliding in as the cards do.
void DrawMenuButton(Rectangle box, const char* label, const char* key, bool selected, int index, float time);
void DrawPanel(Rectangle box, float time); // a dark frame behind a group of things, fading in
void DrawVolumeBar(Rectangle box, int volume, bool muted); // volume from 0 to 10, ten segments
// Splits the text at spaces into lines that fit the width. Returns the number of lines; draw false only counts them.
int DrawWrapped(const char* text, float x, float y, float width, int fontSize, int lineHeight, Color color, bool draw = true);

// A short line rising and fading under the clock, after a choice. Ages with each draw.
void ShowToast(const char* text, Color color);
void DrawToasts(float dt);

// What the HUD shows lags behind the stats, to make changes visible
struct HudFx {
    float health = -1.0f;    // last health seen, negative before the first frame
    float trail = 0.0f;      // health lost to a hit, still shown light before it drains
    float trailDelay = 0.0f; // seconds before the trail drains
    float healGlow = 0.0f;   // 1 to 0 after a heal
    float xpShown = 0.0f;    // ratio of the experience bar drawn, filling smoothly
    int   level = 1;
    float levelPulse = 0.0f; // 1 to 0 after a level up
    float burst = 1.0e9f;    // seconds since the last level up: a ring grows around the hero
};

void HudUpdate(HudFx& hud, const Player& player, float dt);
// barrier: shield left, drawn after the health; past the max health, the bar shrinks to fit it
void DrawHealthBar(const HudFx& hud, const Stats& stats, float barrier);
void DrawXpBar(const HudFx& hud, const Player& player);
void DrawLevelBurst(const HudFx& hud, Vector2 center); // world space

// The run in numbers, two columns from y, rows sliding in one after the other. survived: seconds.
// Returns the bottom of its panel.
float DrawRunRecap(const RunTally& tally, float survived, float y, float time);
