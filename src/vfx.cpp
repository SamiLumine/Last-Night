#include "../include/vfx.hpp"
#include "raymath.h"
#include <iterator>

struct VfxSheet {
    const char* path;
    float       width;  // of a frame, pixels
    float       height;
    int         frames; // eight per row
    float       frameTime;
};

static const VfxSheet SHEETS[] = {
    { nullptr,                         0.0f,   0.0f,   0,  0.0f   },
    { "assets/vfx/tornado.png",         84.0f,  112.0f, 16, 0.070f },
    { "assets/vfx/quickdraw-slash.png", 104.0f, 64.0f,  11, 0.070f },
    { "assets/vfx/sword-combo.png",     104.0f, 64.0f,  14, 0.070f },
    { "assets/vfx/stun-stars.png",      48.0f,  32.0f,  16, 0.075f },
};
static_assert(std::size(SHEETS) == (int)Vfx::COUNT, "one sheet per effect");

static const int COLUMNS = 8;

// Hidden module state, like the sounds: loaded once after the window opens
static Texture2D textures[(int)Vfx::COUNT];

void VfxLoad()
{
    for (int i = 1; i < (int)Vfx::COUNT; i++) textures[i] = LoadTexture(SHEETS[i].path);
}

void VfxUnload()
{
    for (int i = 1; i < (int)Vfx::COUNT; i++) UnloadTexture(textures[i]);
}

float VfxLength(Vfx vfx)
{
    return SHEETS[(int)vfx].frames * SHEETS[(int)vfx].frameTime;
}

static Rectangle Frame(Vfx vfx, float time, bool loop, bool flip)
{
    const VfxSheet& sheet = SHEETS[(int)vfx];
    int frame = (int)(time / sheet.frameTime);
    frame = loop ? frame % sheet.frames : (frame < sheet.frames ? frame : sheet.frames - 1);
    return { (frame % COLUMNS) * sheet.width, (frame / COLUMNS) * sheet.height, flip ? -sheet.width : sheet.width, sheet.height };
}

void VfxDraw(Vfx vfx, Vector2 center, float time, float scale, bool flip, Color tint, bool loop)
{
    if (vfx == Vfx::NONE) return;
    const VfxSheet& sheet = SHEETS[(int)vfx];
    Rectangle dest = { center.x, center.y, sheet.width * scale, sheet.height * scale };
    DrawTexturePro(textures[(int)vfx], Frame(vfx, time, loop, flip), dest, { dest.width / 2.0f, dest.height / 2.0f }, 0.0f, tint);
}

void VfxDrawAlong(Vfx vfx, Vector2 from, Vector2 to, float height, float time, Color tint)
{
    if (vfx == Vfx::NONE) return;
    Vector2 middle = Vector2Lerp(from, to, 0.5f);
    Rectangle dest = { middle.x, middle.y, Vector2Distance(from, to), height };
    float angle = atan2f(to.y - from.y, to.x - from.x) * RAD2DEG;
    DrawTexturePro(textures[(int)vfx], Frame(vfx, time, false, false), dest, { dest.width / 2.0f, dest.height / 2.0f }, angle, tint);
}
