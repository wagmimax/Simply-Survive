#pragma once
#include "enemies.h"

struct Littleone;
struct Corpse;
struct Bloat;
struct Stalker;

struct DifficultyHandler
{
    void handleDifficulty(float gameTime, Littleone& Littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker);

    float difficultyMultiplier;
};