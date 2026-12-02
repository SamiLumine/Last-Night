#include "../include/character.hpp"
#include "../include/config.hpp"
#include <algorithm>

float LifeStealHeal(const Stats& stats)
{
    (void)stats; // shortcut: a flat amount for now, the stats are there for a future scaling
    return LIFE_STEAL;
}

static const char* PassiveDescription(const Character& character, const Stats& stats)
{
    switch (character.passive) {
        case Passive::LIFE_STEAL:
            return TextFormat("Each kill heals %.1f health.", LifeStealHeal(stats));
    }
    return "";
}

void DrawPassive(const Character& character, const Stats& stats)
{
    const Rectangle badge = { 330.0f, 20.0f, 48.0f, 48.0f };

    DrawRectangleRec(badge, Fade(BLACK, 0.6f));
    DrawRectangleLinesEx(badge, 2.0f, GOLD);

    // Blood drop
    DrawCircleV({ badge.x + 24.0f, badge.y + 29.0f }, 11.0f, RED);
    DrawTriangle({ badge.x + 24.0f, badge.y + 8.0f }, { badge.x + 13.5f, badge.y + 26.0f }, { badge.x + 34.5f, badge.y + 26.0f }, RED);

    if (!CheckCollisionPointRec(GetMousePosition(), badge)) return;

    const char* title = TextFormat("%s - %s", character.name, character.passiveName);
    const char* text = PassiveDescription(character, stats);
    const float width = (float)std::max(MeasureText(title, 20), MeasureText(text, 20)) + 20.0f;
    const Rectangle box = { badge.x, badge.y + badge.height + 6.0f, width, 58.0f };

    DrawRectangleRec(box, Fade(BLACK, 0.85f));
    DrawRectangleLinesEx(box, 2.0f, GOLD);
    DrawText(title, (int)box.x + 10, (int)box.y + 6, 20, GOLD);
    DrawText(text, (int)box.x + 10, (int)box.y + 32, 20, WHITE);
}
