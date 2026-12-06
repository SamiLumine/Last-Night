#include "../include/ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>

// Timing of the menus, in seconds and pixels
static const float FADE_TIME   = 0.25f; // the backdrop darkens
static const float TITLE_TIME  = 0.35f; // the title pops
static const float CARD_START  = 0.10f; // the first card waits for the title
static const float CARD_DELAY  = 0.07f; // between two cards
static const float CARD_TIME   = 0.35f; // a card slides...
static const float CARD_RISE   = 70.0f; // ...from this far below
static const float RAYS_RADIUS = 330.0f;
static const float RAYS_SPEED  = 18.0f; // degrees per second

// HUD
static const float TRAIL_DELAY = 0.4f;   // the health lost stays this long...
static const float TRAIL_SPEED = 0.6f;   // ...then drains at this share of the max health per second
static const float HEAL_SHOWN  = 0.005f; // a heal of this share of the max health in one frame lights the bar
static const float LOW_HEALTH  = 0.3f;   // under this share, the bar pulses red
static const Color SHIELD_COLOR = { 160, 130, 255, 255 }; // barrier and Arcane Ward, after the health
static const float XP_FOLLOW   = 8.0f;   // speed of the bar toward the experience
static const float BURST_TIME  = 0.7f;
static const float BURST_RADIUS = 260.0f;

// Toasts
static const float TOAST_LIFE = 1.6f;
static const float TOAST_Y    = 150.0f; // the newest, others stack above
static const int   TOAST_SIZE = 30;

float EaseOutCubic(float t)
{
    float u = 1.0f - std::clamp(t, 0.0f, 1.0f);
    return 1.0f - u * u * u;
}

float EaseOutBack(float t)
{
    const float c1 = 1.70158f;
    float u = std::clamp(t, 0.0f, 1.0f) - 1.0f;
    return 1.0f + (c1 + 1.0f) * u * u * u + c1 * u * u;
}

void DrawBackdrop(float time)
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f * EaseOutCubic(time / FADE_TIME)));
}

Texture2D LoadIcon(const char* name)
{
    return LoadTexture(TextFormat("assets/icons/%s.png", name));
}

void DrawPixelIcon(const Texture2D& icon, Vector2 center, int scale, Color tint)
{
    DrawTextureEx(icon, { floorf(center.x - icon.width * scale / 2.0f), floorf(center.y - icon.height * scale / 2.0f) }, 0.0f, (float)scale, tint);
}

void DrawIconCount(int count, Vector2 corner)
{
    const char* text = TextFormat("%d", count);
    const int width = MeasureText(text, 20);
    DrawRectangle((int)corner.x - width - 4, (int)corner.y - 20, width + 4, 20, Fade(BLACK, 0.7f));
    DrawText(text, (int)corner.x - width - 2, (int)corner.y - 20, 20, WHITE);
}

int MenuNavigate(int& selected, int count, bool horizontal)
{
    if (IsKeyPressed(horizontal ? KEY_LEFT : KEY_UP)) selected = (selected + count - 1) % count;
    if (IsKeyPressed(horizontal ? KEY_RIGHT : KEY_DOWN)) selected = (selected + 1) % count;
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ? selected : -1;
}

void DrawMenuButton(Rectangle box, const char* label, const char* key, bool selected, int index, float time)
{
    if (!CardIntro(box, index, time)) return;
    const int textY = (int)(box.y + (box.height - 28.0f) / 2.0f);

    if (selected) { // gold, with a marker and a slow glow
        float glow = 0.5f + 0.5f * sinf(time * 4.0f);
        DrawRectangleRec(box, Color{ 70, 55, 20, 230 });
        DrawRectangleRec(box, Fade(GOLD, 0.08f + 0.08f * glow));
        DrawRectangleLinesEx(box, 3.0f, GOLD);
        DrawTriangle({ box.x + 14.0f, box.y + box.height / 2.0f - 9.0f }, { box.x + 14.0f, box.y + box.height / 2.0f + 9.0f }, { box.x + 26.0f, box.y + box.height / 2.0f }, GOLD);
    }
    else {
        DrawRectangleRec(box, Fade(DARKBLUE, 0.75f));
        DrawRectangleLinesEx(box, 2.0f, Fade(WHITE, 0.45f));
    }
    DrawShadowedText(label, (int)box.x + 40, textY, 28, selected ? GOLD : WHITE);
    if (key) DrawText(key, (int)(box.x + box.width) - 16 - MeasureText(key, 20), textY + 5, 20, selected ? Fade(GOLD, 0.8f) : GRAY);
    DrawCardShine(box, index, time);
}

void DrawPanel(Rectangle box, float time)
{
    float alpha = EaseOutCubic(time / FADE_TIME);
    DrawRectangleRec(box, Fade(Color{ 10, 12, 30, 255 }, 0.75f * alpha));
    DrawRectangleLinesEx(box, 2.0f, Fade(GOLD, 0.35f * alpha));
}

void DrawVolumeBar(Rectangle box, int volume, bool muted)
{
    const float gap = 4.0f;
    const float width = (box.width - 9.0f * gap) / 10.0f;
    for (int i = 0; i < 10; i++) {
        Rectangle segment = { box.x + i * (width + gap), box.y, width, box.height };
        bool lit = i < volume;
        DrawRectangleRec(segment, lit ? (muted ? GRAY : GOLD) : Fade(WHITE, 0.12f));
        if (lit && !muted) DrawRectangle((int)segment.x, (int)segment.y, (int)segment.width, 3, Color{ 255, 240, 170, 255 }); // a lit top edge
    }
}

void DrawShadowedText(const char* text, int x, int y, int size, Color color)
{
    DrawText(text, x + size / 15 + 1, y + size / 15 + 1, size, Fade(BLACK, 0.7f * color.a / 255.0f));
    DrawText(text, x, y, size, color);
}

void DrawMenuTitle(const char* text, float y, float size, Color color, float time, bool rays)
{
    const float pop = EaseOutBack(time / TITLE_TIME);
    const Vector2 center = { GetScreenWidth() / 2.0f, y + size / 2.0f };

    if (rays) { // twelve beams turning slowly, growing out of the title
        float radius = RAYS_RADIUS * EaseOutCubic(time / (TITLE_TIME * 1.5f));
        for (int i = 0; i < 12; i++) {
            float angle = time * RAYS_SPEED + i * 30.0f;
            DrawCircleSector(center, radius, angle, angle + 12.0f, 8, Fade(color, 0.11f));
        }
    }

    int fontSize = (int)(size * (0.4f + 0.6f * pop));
    if (fontSize < 10) return;
    DrawShadowedText(text, (int)(center.x - MeasureText(text, fontSize) / 2.0f), (int)(center.y - fontSize / 2.0f), fontSize, color);
}

static float CardProgress(int index, float time)
{
    return (time - CARD_START - index * CARD_DELAY) / CARD_TIME;
}

bool CardIntro(Rectangle& box, int index, float time)
{
    float progress = CardProgress(index, time);
    if (progress <= 0.0f) return false;
    box.y += CARD_RISE * (1.0f - EaseOutBack(progress));
    return true;
}

void DrawCardShine(Rectangle box, int index, float time)
{
    float progress = CardProgress(index, time);
    if (progress >= 1.0f) return;
    DrawRectangleRec(box, Fade(WHITE, 0.5f * (1.0f - std::clamp(progress, 0.0f, 1.0f))));
}

struct Toast {
    char  text[64];
    Color color;
    float age;
    bool  active;
};

static Toast toasts[4]; // hidden state, like the sounds: one stack for the whole game

void ShowToast(const char* text, Color color)
{
    Toast* slot = std::max_element(std::begin(toasts), std::end(toasts), [](const Toast& a, const Toast& b) {
        return (a.active ? a.age : TOAST_LIFE) < (b.active ? b.age : TOAST_LIFE); // a free slot, else the oldest
    });
    snprintf(slot->text, sizeof slot->text, "%s", text);
    slot->color = color;
    slot->age = 0.0f;
    slot->active = true;
}

void DrawToasts(float dt)
{
    for (Toast& toast : toasts) {
        if (!toast.active) continue;
        toast.age += dt;
        if (toast.age >= TOAST_LIFE) { toast.active = false; continue; }

        int younger = 0; // the newest stays lowest
        for (const Toast& other : toasts) younger += other.active && other.age < toast.age;

        float alpha = std::min(1.0f, (TOAST_LIFE - toast.age) / 0.5f);
        int size = (int)(TOAST_SIZE * (0.6f + 0.4f * EaseOutBack(toast.age / 0.25f)));
        float y = TOAST_Y - younger * (TOAST_SIZE + 6.0f) - toast.age * 20.0f;
        DrawShadowedText(toast.text, (GetScreenWidth() - MeasureText(toast.text, size)) / 2, (int)y, size, Fade(toast.color, alpha));
    }
}

void HudUpdate(HudFx& hud, const Player& player, float dt)
{
    const Stats stats = player.getStats();
    const float health = stats.currentHealth;
    if (hud.health < 0.0f) hud.health = hud.trail = health; // first frame of a run

    if (health < hud.health) hud.trailDelay = TRAIL_DELAY; // each hit holds the trail again
    if (health - hud.health >= HEAL_SHOWN * stats.maxHealth) hud.healGlow = 1.0f;
    hud.health = health;

    hud.trailDelay -= dt;
    if (hud.trail < health) hud.trail = health;
    else if (hud.trailDelay <= 0.0f) hud.trail = std::max(health, hud.trail - TRAIL_SPEED * stats.maxHealth * dt);
    hud.healGlow = std::max(0.0f, hud.healGlow - 3.0f * dt);

    if (player.getLevel() != hud.level) {
        hud.level = player.getLevel();
        hud.levelPulse = 1.0f;
        hud.burst = 0.0f;
        hud.xpShown = 0.0f;
    }
    float xp = std::min(1.0f, player.getXp() / player.XpForNextLevel());
    hud.xpShown += (xp - hud.xpShown) * std::min(1.0f, XP_FOLLOW * dt);
    hud.levelPulse = std::max(0.0f, hud.levelPulse - 2.0f * dt);
    hud.burst += dt;
}

void DrawHealthBar(const HudFx& hud, const Stats& stats, float barrier)
{
    const Rectangle frame = { 20.0f, 20.0f, 300.0f, 28.0f };
    const float share = stats.currentHealth / stats.maxHealth;
    const float full = std::max(stats.maxHealth, stats.currentHealth + barrier); // the whole bar
    const float pixels = frame.width / full;

    DrawRectangleRec(frame, Fade(BLACK, 0.6f));
    DrawRectangleRec({ frame.x, frame.y, pixels * std::min(full, hud.trail), frame.height }, Fade(Color{ 255, 220, 160, 255 }, 0.85f));
    DrawRectangleRec({ frame.x, frame.y, pixels * stats.currentHealth, frame.height }, RED);
    if (barrier > 0.0f) {
        Rectangle shield = { frame.x + pixels * stats.currentHealth, frame.y, pixels * barrier, frame.height };
        DrawRectangleRec(shield, SHIELD_COLOR);
        DrawRectangleRec({ shield.x, shield.y, shield.width, 4.0f }, Fade(WHITE, 0.6f)); // a sheen on top, apart from the trail
    }

    Color border = WHITE;
    if (share < LOW_HEALTH && stats.currentHealth > 0.0f) border = Fade(RED, 0.5f + 0.5f * sinf((float)GetTime() * 8.0f)); // danger
    DrawRectangleLinesEx(frame, 2.0f, border);
    if (hud.healGlow > 0.0f) DrawRectangleLinesEx({ frame.x - 2.0f, frame.y - 2.0f, frame.width + 4.0f, frame.height + 4.0f }, 3.0f, Fade(GREEN, hud.healGlow));
    const char* health = TextFormat("%.0f / %.0f", stats.currentHealth, stats.maxHealth);
    DrawText(health, 30, 24, 20, WHITE);
    if (barrier >= 0.5f) DrawText(TextFormat("+%.0f", barrier), 30 + MeasureText(health, 20) + 8, 24, 20, Color{ 215, 200, 255, 255 });
}

void DrawXpBar(const HudFx& hud, const Player& player)
{
    const Rectangle frame = { 20.0f, 54.0f, 300.0f, 14.0f };
    const Rectangle fill = { frame.x, frame.y, frame.width * hud.xpShown, frame.height };

    DrawRectangleRec(frame, Fade(BLACK, 0.6f));
    DrawRectangleRec(fill, SKYBLUE);
    if (fill.width > 2.0f) { // a glint running along the filled part
        BeginScissorMode((int)fill.x, (int)fill.y, (int)fill.width, (int)fill.height);
        float x = fill.x - 30.0f + fmodf((float)GetTime() * 150.0f, fill.width + 60.0f);
        DrawRectangleGradientH((int)x, (int)fill.y, 30, (int)fill.height, Fade(WHITE, 0.0f), Fade(WHITE, 0.5f));
        EndScissorMode();
    }
    DrawRectangleLinesEx(frame, 2.0f, WHITE);

    int size = (int)(20.0f + 10.0f * hud.levelPulse);
    const char* level = TextFormat("Level %d", player.getLevel());
    DrawText(level, 20, 74 - (size - 20) / 2, size, hud.levelPulse > 0.0f ? GOLD : WHITE);
    DrawText("TAB: stats", 20 + std::max(90, MeasureText(level, size) + 14), 77, 16, LIGHTGRAY); // pushed aside while the level grows
}

// 12345, 12.3k, 1.2M: big totals stay short
static void FormatAmount(char* out, size_t size, float value)
{
    if (value >= 1.0e6f) snprintf(out, size, "%.1fM", value / 1.0e6f);
    else if (value >= 1.0e5f) snprintf(out, size, "%.0fk", value / 1.0e3f);
    else snprintf(out, size, "%.0f", value);
}

float DrawRunRecap(const RunTally& tally, float survived, float y, float time)
{
    struct Row { const char* label; char value[16]; Color color; };
    Row rows[2][8];
    int count[2] = { 0, 0 };
    auto add = [&](int column, const char* label, float value, Color color) {
        Row& row = rows[column][count[column]++];
        row.label = label;
        row.color = color;
        FormatAmount(row.value, sizeof row.value, value);
    };

    add(0, "Kills", (float)tally.kills, WHITE);
    add(0, "Kills per minute", tally.kills * 60.0f / std::max(1.0f, survived), WHITE);
    add(0, "Damage dealt", tally.dealt, ORANGE);
    add(0, "Biggest hit", tally.biggestHit, GOLD);
    if (tally.manaSpent > 0.0f) add(0, "Mana spent", tally.manaSpent, SKYBLUE);

    add(1, "Damage taken", tally.taken, RED);
    if (tally.absorbed >= 1.0f) add(1, "Absorbed", tally.absorbed, VIOLET);
    if (tally.avoided > 0) add(1, "Hits avoided", (float)tally.avoided, LIGHTGRAY);
    static const char* SOURCES[] = { "Healed: regeneration", "Healed: life steal", "Healed: aura", "Healed: Taunt", "Healed: level ups", "Healed: mana spent" };
    static_assert(std::size(SOURCES) == (size_t)HealSource::COUNT, "one label per heal source");
    for (int i = 0; i < (int)HealSource::COUNT; i++)
        if (tally.healed[i] >= 1.0f) add(1, SOURCES[i], tally.healed[i], GREEN);

    const float columnWidth = 380.0f, gap = 60.0f, rowHeight = 32.0f;
    const float left = (GetScreenWidth() - 2.0f * columnWidth - gap) / 2.0f;
    const int lines = std::max(count[0], count[1]);
    const float panelAlpha = EaseOutCubic(time / FADE_TIME);
    const Rectangle panel = { left - 24.0f, y - 16.0f, 2.0f * columnWidth + gap + 48.0f, lines * rowHeight + 24.0f };
    DrawRectangleRec(panel, Fade(BLACK, 0.5f * panelAlpha));

    for (int column = 0; column < 2; column++) {
        for (int i = 0; i < count[column]; i++) {
            float progress = std::clamp(CardProgress(i, time), 0.0f, 1.0f);
            if (progress <= 0.0f) continue;
            const Row& row = rows[column][i];
            int x = (int)(left + column * (columnWidth + gap));
            int rowY = (int)(y + i * rowHeight + 12.0f * (1.0f - EaseOutCubic(progress)));
            DrawText(row.label, x, rowY, 22, Fade(LIGHTGRAY, progress));
            DrawText(row.value, x + (int)columnWidth - MeasureText(row.value, 22), rowY, 22, Fade(row.color, progress));
        }
    }
    return panel.y + panel.height;
}

void DrawLevelBurst(const HudFx& hud, Vector2 center)
{
    if (hud.burst >= BURST_TIME) return;
    float progress = hud.burst / BURST_TIME;
    for (int i = 0; i < 2; i++) { // two rings, the second a little behind
        float local = std::clamp(progress * 1.3f - i * 0.3f, 0.0f, 1.0f);
        if (local <= 0.0f || local >= 1.0f) continue;
        float radius = 30.0f + BURST_RADIUS * EaseOutCubic(local);
        DrawRing(center, radius - 6.0f, radius, 0.0f, 360.0f, 48, Fade(GOLD, 1.0f - local));
    }
}

int DrawWrapped(const char* text, float x, float y, float width, int fontSize, int lineHeight, Color color, bool draw)
{
    char line[256] = "";
    int lines = 0;
    const char* word = text;
    while (*word != '\0') {
        const char* end = word;
        while (*end != '\0' && *end != ' ') end++;

        char candidate[256];
        snprintf(candidate, sizeof candidate, "%s%s%.*s", line, line[0] != '\0' ? " " : "", (int)(end - word), word);
        if (line[0] != '\0' && MeasureText(candidate, fontSize) > width) {
            if (draw) DrawText(line, (int)x, (int)y + lines * lineHeight, fontSize, color);
            lines++;
            snprintf(line, sizeof line, "%.*s", (int)(end - word), word);
        }
        else {
            snprintf(line, sizeof line, "%s", candidate);
        }
        word = *end == ' ' ? end + 1 : end;
    }
    if (line[0] == '\0') return lines;
    if (draw) DrawText(line, (int)x, (int)y + lines * lineHeight, fontSize, color);
    return lines + 1;
}

void DrawPadlock(Vector2 center)
{
    DrawRing({ center.x, center.y - 6.0f }, 7.0f, 10.0f, 180.0f, 360.0f, 16, GRAY);
    DrawRectangleRec({ center.x - 13.0f, center.y - 6.0f, 26.0f, 20.0f }, GRAY);
    DrawCircleV({ center.x, center.y + 2.0f }, 3.0f, BLACK);
}
