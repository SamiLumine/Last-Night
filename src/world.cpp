#include "world.hpp"


void InitWorld(World& world)
{
    float groundHeight = GetScreenHeight() / 7.0f;

    world.ground = {
        0.0f,
        GetScreenHeight() - groundHeight,
        (float)GetScreenWidth(),
        groundHeight
    };
}