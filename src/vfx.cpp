#include "../include/vfx.hpp"
#include "raymath.h"
#include <iterator>

struct VfxSheet {
    const char* path;
    float       width;  // of a frame, pixels
    float       height;
    int         frames; // eight per row
    float       frameTime;
    float       ground; // height of its ground line in the frame (pixels, the sheet's pivot), 0 if it floats
};

static const VfxSheet SHEETS[] = {
    { nullptr,                         0.0f,   0.0f,   0,  0.0f,   0.0f   },
    { "assets/vfx/tornado.png",         84.0f,  112.0f, 16, 0.070f, 102.0f },
    { "assets/vfx/quickdraw-slash.png", 104.0f, 64.0f,  11, 0.070f, 0.0f   },
    { "assets/vfx/sword-combo.png",     104.0f, 64.0f,  14, 0.070f, 0.0f   },
    { "assets/vfx/stun-stars.png",      48.0f,  32.0f,  16, 0.075f, 0.0f   },
    { "assets/vfx/arcane-beam.png",     168.0f, 64.0f,  8,  0.075f, 0.0f   },
    { "assets/vfx/meteor-strike.png",   96.0f,  96.0f,  26, 0.060f, 82.0f  },
    { "assets/vfx/frost-nova.png",      120.0f, 76.0f,  18, 0.080f, 50.0f  },
    { "assets/vfx/arrow-flight.png",    51.0f,  15.0f,  8,  0.060f, 0.0f   },
    { "assets/vfx/roar-wave.png",       128.0f, 104.0f, 15, 0.070f, 0.0f   },
    { "assets/vfx/shield-bubble.png",   72.0f,  88.0f,  16, 0.075f, 0.0f   },
    { "assets/vfx/ground-slam.png",     128.0f, 64.0f,  19, 0.070f, 44.0f  },
    { "assets/vfx/burning-aura.png",    48.0f,  64.0f,  12, 0.075f, 60.0f  },
    { "assets/vfx/arcane-bolt.png",     68.0f,  32.0f,  8,  0.060f, 0.0f   },
    { "assets/vfx/small-explosion.png", 64.0f,  64.0f,  14, 0.060f, 0.0f   },
    { "assets/vfx/time-stop.png",       144.0f, 144.0f, 28, 0.060f, 0.0f   },
    { "assets/vfx/mana-shield.png",     80.0f,  76.0f,  20, 0.070f, 28.0f  },
    { "assets/vfx/gravity-well.png",    112.0f, 100.0f, 24, 0.070f, 0.0f   },
    { "assets/vfx/power-up-aura.png",   56.0f,  56.0f,  14, 0.070f, 52.0f  },
    { "assets/vfx/lightning-impact.png", 64.0f, 64.0f,  12, 0.060f, 0.0f   },
    { "assets/vfx/blood-nova.png",      96.0f,  96.0f,  16, 0.070f, 0.0f   },
    { "assets/vfx/blink-out.png",       64.0f,  80.0f,  19, 0.060f, 75.0f  },
    { "assets/vfx/angel-feathers.png",  56.0f,  72.0f,  21, 0.070f, 0.0f   },
    { "assets/vfx/scythe-reap.png",     96.0f,  92.0f,  16, 0.070f, 0.0f   },
    { "assets/vfx/parry.png",           96.0f,  80.0f,  13, 0.060f, 0.0f   },
    { "assets/vfx/earth-spike.png",     128.0f, 64.0f,  22, 0.070f, 58.0f  },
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

Vector2 VfxSize(Vfx vfx)
{
    return { SHEETS[(int)vfx].width, SHEETS[(int)vfx].height };
}

float VfxGround(Vfx vfx)
{
    const VfxSheet& sheet = SHEETS[(int)vfx];
    return sheet.ground > 0.0f ? sheet.ground - sheet.height / 2.0f : 0.0f;
}

static Rectangle Frame(Vfx vfx, float time, bool loop, bool flip)
{
    const VfxSheet& sheet = SHEETS[(int)vfx];
    int frame = (int)(time / sheet.frameTime);
    frame = loop ? frame % sheet.frames : (frame < sheet.frames ? frame : sheet.frames - 1);
    return { (frame % COLUMNS) * sheet.width, (frame / COLUMNS) * sheet.height, flip ? -sheet.width : sheet.width, sheet.height };
}

void VfxDraw(Vfx vfx, Vector2 center, float time, float scale, float rotation, bool flip, Color tint, bool loop)
{
    if (vfx == Vfx::NONE) return;
    const VfxSheet& sheet = SHEETS[(int)vfx];
    Rectangle dest = { center.x, center.y, sheet.width * scale, sheet.height * scale };
    DrawTexturePro(textures[(int)vfx], Frame(vfx, time, loop, flip), dest, { dest.width / 2.0f, dest.height / 2.0f }, rotation, tint);
}

void VfxDrawAlong(Vfx vfx, Vector2 from, Vector2 to, float height, float time, Color tint)
{
    if (vfx == Vfx::NONE) return;
    Vector2 middle = Vector2Lerp(from, to, 0.5f);
    Rectangle dest = { middle.x, middle.y, Vector2Distance(from, to), height };
    float angle = atan2f(to.y - from.y, to.x - from.x) * RAD2DEG;
    DrawTexturePro(textures[(int)vfx], Frame(vfx, time, false, false), dest, { dest.width / 2.0f, dest.height / 2.0f }, angle, tint);
}
