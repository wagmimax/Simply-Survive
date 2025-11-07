#pragma once
#include "raylib.h"
#include "Player.h"
#include "enemies.h"
#include "raymath.h"
#include<vector>

struct Powers
{

    Texture2D texture;
    float damage;
    float timer;
    int level;
};

struct octoShot: Powers
{
    void checkCollision(Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse);
    void initPellets(Vector2 pos, Rectangle bod);
    void draw();
    void upgrade();

    octoShot();


    std::vector<Vector2> direction;
    std::vector<Vector2> position;
    std::vector<bool> isActive;
    std::vector<int> pellets;
    bool shot = false;
    float speed;
};

struct shadowBeam: Powers
{
    void initBeam(Rectangle playerBody, Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse);
    void draw(std::vector<int>& littleoneHealthbars, std::vector<int>& stalkerHealthbars, std::vector<int>& bloatHealthbars, std::vector<int>& corpseHealthbars);
    void upgrade();

    shadowBeam();

    std::vector<int> littleonesHealthbarPos;
    std::vector<int> stalkerHealthbarPos;
    std::vector<int> bloatHealthbarPos;
    std::vector<int> corpseHealthbarPos;
    std::vector<Vector2> arc;
    Vector2 area;
    unsigned char fadeControl;
    bool isActive;
    bool isReady = false;
    int arcs;
};

struct swipe: Powers
{
    swipe();
    void animate(char playerDirection, Vector2 playerPos);
    void checkCollision(Player player, Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker);
    void upgrade();

    Vector2 swipePos;
    bool onCooldown;
    int swipeFrameWidth;
    int swipeFrameHeight;
    int swipeCurrentFrame;
    float swipeFrameTime;
    float swipeFrameCounter;
    Rectangle swipeRec;
    Texture2D texture;
    float force;
    float cooldownTimer;
    bool swipeProcessed;
};

struct lichPool: Powers
{
    lichPool();
    void animate(Vector2 playerCenter);
    void checkCollision(Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse, Vector2 playerCenter);
    void upgrade();

    float radius;
    float cooldown;
    Vector2 poolPos;
    Texture2D texture;
    int poolFrameWidth;
    int poolFrameHeight;
    int poolCurrentFrame;
    float poolFrameTime;
    float poolFrameCounter;
    float frameCooldownTimer;
    float cooldownTimer;
    bool poolProcessed;
    bool onCooldown;
    float frameCooldown;
};

struct eldritchBlast: Powers
{
    eldritchBlast();
    void animate(Vector2 playerCenter, char currentDirection, Color& playerColor);
    void checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker);
    void upgrade();

    float cooldown;
    Color blastColor;
    bool blastReady;
    Vector2 blastPosStart;
    Vector2 blastPosEnd;
    float fadeControl;
    float endWidth;
    float beamSpeed;
    bool onCooldown;
    float cooldownTimer;
    float blastThickness;
    Rectangle blastHitbox;
};

struct shuriken: Powers
{
    shuriken();
    void rotateShuriken(Vector2 playerCenter);
    void checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker);
    void updateShurikens(int newAmount);
    void upgrade();

    Texture2D texture;
    Vector2 circlePosition;
    int amount;

    std::vector<float> currentAngles;
    std::vector<Vector2> circlePositions;

    bool cooldown;
    float tickrate;
    float tickrateTimer;
};

struct flurry: Powers
{
    flurry();
    Vector2 calculateDirectionVector(float angle);
    float calculateRotationAngle(Vector2 direction);
    void draw(Vector2 playerCenter);
    void initAngles(Vector2 playerCenter);
    void checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker);
    void upgrade();

    Texture2D texture;
    std::vector<Vector2> directions;
    std::vector<int> angles;
    std::vector<Vector2> positions;
    std::vector<float> flurryTimer;
    float flurryOffset;
    int count;
    int angle;
    bool cooldown;
    float cooldownTimer;
    float tickrate;
    bool initCooldown;
    float initTimer;
    float initCooldownTime;
};