#pragma once
#include "raylib.h"
#include "box2d.h"
#include "Player.h"
#include "difficultyhandler.h"
#include<iostream>
#include<vector>

struct enemies
{

    virtual void move(float playerY, float playerX, float playerWidth, float playerHeight);
    virtual void spawn(float playerY, float playerX);
    virtual void checkHealth(std::vector<Vector2>& gems);

    float speed;
    float damage;
    float health;
    int amount;
    int dens;
    Texture2D texture;
    std::vector<int> healthbars;
    std::vector<Vector2> position;
    std::vector<Rectangle> body;
    std::vector<int> projectileTimer;

    //box2d
    std::vector<b2Body*> physicsBody;
    b2World* world;
    bool fixedRotation;

    void createPhysicsBody(int index);
    void updateFromPhysics();

    virtual ~enemies() = default;
};

struct Littleone: public enemies
{
    Littleone();
};

struct Corpse: public enemies
{
    Corpse();
};

struct Bloat: public enemies
{
    void checkCollisionPlayer(Player& player);
    Bloat();
};

struct Stalker: public enemies
{
    Stalker();
    void projectileCollision(Player& player);
    void initProjectile(Rectangle playerBody, Rectangle stalkerBody);
    void shoot();
    void move(float playerX, float playerY, float playerWidth, float playerHeight) override;
    void spawn(float playerY, float playerX) override;
    void checkHealth(std::vector<Vector2>& gems) override;

    Texture2D projectileTexture;
    std::vector<Vector2> projectiles;
    std::vector<Vector2> projectileDirections;
    int sight;
    int projectileSpeed;
    bool shot;
};