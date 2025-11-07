#pragma once
#include "raylib.h"
#include "enemies.h"
#include "Powers.h"

typedef enum Rewards{OCTOSHOT = 0, SHADOWBEAM, PLAYERHEALTH, PLAYERSPEED, PLAYERREGEN, XPMULTIPLIER, SWIPE, LICHPOOL, ELDRITCHBLAST, SHURIKEN, FLURRY}Rewards;

struct Levelhandler
{
    Levelhandler();
    void gemCollisionListener(Rectangle playerBody);
    void levelUp(Player& player, octoShot&, shadowBeam&, swipe& swipePower, lichPool& lichPoolPower, eldritchBlast& eldritchBlastPower,
        shuriken& shurikenPower, flurry& flurryPower,
        Vector2 screenCenter, Camera2D camera);
     
    Texture2D texture2;
    bool randomized;
    std::vector<std::string> titles;
    bool upgradeScreen;
    std::vector<Vector2> gems;
    int reward1;
    int reward2;
    Texture2D texture;
    float XPmultiplier;
    int currentXP;
    int neededXP;
    Rectangle XPbar;
    float barWidth;
    float barHeight;
    float barX;
    float barY;
    int playerLevel;
};