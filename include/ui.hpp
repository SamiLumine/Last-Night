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

// Pixel art icons of assets/icons/, 24x24 pixels. Only whole scales keep their pixels sharp.
Texture2D LoadIcon(const char* name);
void DrawPixelIcon(const Texture2D& icon, Vector2 center, int scale, Color tint);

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
