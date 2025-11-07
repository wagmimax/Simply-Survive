#include "difficultyhandler.h"

void DifficultyHandler::handleDifficulty(float gameTime, Littleone& Littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker)
{
    if(gameTime >= 0 && gameTime <= 60) //1:00
    {   
        corpse.amount = 10;
        corpse.health = 10.0f;
    }
    if(gameTime >= 61 && gameTime <= 120) 
    {
        corpse.amount = 30;
        corpse.health = 15.0f;
    }
    if(gameTime >= 121 && gameTime <= 300)
    {
        corpse.amount = 50;

        bloat.amount = 3;
        bloat.health = 30.0f;

        stalker.amount = 3;
        stalker.health = 15.0f;
    }
    if(gameTime >= 301 && gameTime <= 330)
    {
        Littleone.amount = 5;
        Littleone.health = 10.0f;
        Littleone.speed = 1.3f;
    }
    if(gameTime >= 331 && gameTime <= 420)
    {
        Littleone.amount = 0;

        corpse.amount = 100;
        corpse.health = 20.0f;

        bloat.amount = 8;
        bloat.health = 50.0f;

        stalker.amount = 5;
        stalker.health = 20.0f;
    }
    if(gameTime >= 421 && gameTime <= 540)
    {
        Littleone.amount = 20;
        Littleone.health = 20.0f;
        Littleone.speed = 1.7f;

        corpse.amount = 200;
        corpse.health = 40.0f;

        bloat.amount = 15;
        bloat.health = 100.0f;

        stalker.amount = 12;
        stalker.health = 35.0f;
    }
    if(gameTime >= 541)
    {
        Littleone.amount = 50;
        Littleone.health = 45.0f;

        corpse.amount = 400.0f;
        corpse.health = 60.0f;

        bloat.amount = 20;
        bloat.health = 150.0f;

        stalker.amount = 15;
        stalker.health = 50.0f;
    }
}