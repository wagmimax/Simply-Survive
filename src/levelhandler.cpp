#include "levelhandler.h"
#include "raylib.h"
#include "box2d.h"
#include "Player.h"
#include "enemies.h"
#include "Powers.h"
#include <iostream>
#include <string>
#include <random>

Levelhandler::Levelhandler()
{
    texture = LoadTexture("../textures/gem.png");
    neededXP = 10;
    currentXP = 0;
    barWidth = 18;
    barHeight = 3;
    upgradeScreen = false;
    XPmultiplier = 1.0f;
    randomized = false;
    texture2 = LoadTexture("../textures/button.png");

    titles.push_back("Octo Shot Upgrade");
    titles.push_back("Shadow Beam Upgrade");
    titles.push_back("+25% Max Health");
    titles.push_back("+5% Move Speed");
    titles.push_back("+25% Regeneration");
    titles.push_back("+15% XP Gain");
    titles.push_back("Swipe Upgrade");
    titles.push_back("Lich Pool Upgrade");
    titles.push_back("Eldritch Blast Upgrade");
    titles.push_back("Shuriken Upgrade");
    titles.push_back("Flurry Upgrade");
}

void Levelhandler::gemCollisionListener(Rectangle playerBody)
{
    for(int i = 0; i < gems.size(); i++)
    {
        if(CheckCollisionCircleRec(gems[i], 2, playerBody))
        {
            currentXP += 1 * XPmultiplier;
            gems.erase(gems.begin() + i);

            if(currentXP >= neededXP)
            {
                currentXP = 0;
                neededXP += 3;
                upgradeScreen = true;
            }
        }
    }
}

void Levelhandler::levelUp(Player& player, octoShot& octoShotPower, shadowBeam& shadowBeamPower, swipe& swipePower, lichPool& lichPoolPower, 
eldritchBlast& eldritchBlastPower, shuriken& shurikenPower, flurry& flurryPower,
Vector2 screenCenter, Camera2D camera)
{
    //yes, this code is awful and probably better ways to do this
    int selection = -1;

    // Define the button rectangles
    Rectangle button1 = { screenCenter.x - 150, screenCenter.y - 50, 125, 75 };
    Rectangle button2 = { screenCenter.x + 25, screenCenter.y - 50, 125, 75 };

    // Draw the rectangles
    DrawTexture(texture2, button1.x, button1.y, WHITE);
    DrawTexture(texture2, button2.x, button2.y, WHITE);

    // Get the mouse position in screen coordinates
    Vector2 mousePoint = GetMousePosition();
    Vector2 mousePointWorld = GetScreenToWorld2D(mousePoint, camera);

    if(!randomized)
    {
        std::random_device rd;
        std::uniform_int_distribution<int> rewardSelector(0, 10); // Pick a side of the screen

        reward1 = rewardSelector(rd);
        reward2 = rewardSelector(rd);

    while (reward1 == reward2) 
    {
        reward2 = rewardSelector(rd);
    }
    
    randomized = true;
    }
    
    const char* text1 = titles[reward1].c_str();
    int textWidth1 = MeasureText(text1, 10);
    int textHeight1 = 10; // Font size is 10
    DrawText(text1, button1.x + (button1.width - textWidth1) / 2, button1.y + (button1.height - textHeight1) / 2, 10, BLACK);

    const char* text2 = titles[reward2].c_str();
    int textWidth2 = MeasureText(text2, 10);
    int textHeight2 = 10; // Font size is 10
    DrawText(text2, button2.x + (button2.width - textWidth2) / 2, button2.y + (button2.height - textHeight2) / 2, 10, BLACK);

    // Check if the mouse click is within button1 and button2
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if (CheckCollisionPointRec(mousePointWorld, button1))
        {
            std::cout << "selected reward 1 ";
            selection = reward1;
        }
        if (CheckCollisionPointRec(mousePointWorld, button2))
        {
            std::cout << "selected reward 2";
            selection = reward2;
        }
    }

    
    switch(selection)
    {
        case OCTOSHOT:
        {   
            octoShotPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case SHADOWBEAM:
        {
            shadowBeamPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case PLAYERHEALTH:
        {
            player.maxHealth *= 1.25;
            randomized = false;
            upgradeScreen = false;
        }break;
        case PLAYERSPEED:
        {
            player.speed *= 1.05;
            randomized = false;
            upgradeScreen = false;
        }break;
        case PLAYERREGEN:
        {
            player.regenRate *= 1.25;
            randomized = false;
            upgradeScreen = false;
        }break;
        case XPMULTIPLIER:
        {
            XPmultiplier += 0.15;
            randomized = false;
            upgradeScreen = false;
        }break;
        case SWIPE:
        {
            swipePower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case LICHPOOL:
        {
            lichPoolPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case ELDRITCHBLAST:
        {
            eldritchBlastPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case SHURIKEN:
        {
            shurikenPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }break;
        case FLURRY:
        {
            flurryPower.upgrade();
            randomized = false;
            upgradeScreen = false;
        }
    }
}