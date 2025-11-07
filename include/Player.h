#pragma once
#include "raylib.h"
#include "box2d.h"

struct Player
{
    Player();

    void move(float dt);
    void NormalizeVector(Vector2& vector);
    
    void takeDamage();
    void regenHealth();
    void updateInvincibility();

    float regenRate;
    int regenTimer;
    int invincibilityTimer;
    char currentDirection;
    bool isInvincible;
    float maxHealth;
    float currentHealth;
    Vector2 position;
    Rectangle body;
    Texture2D texture;
    float speed;
    Vector2 movement;
    float barWidth;
    float barHeight;
    float barX;
    float barY;
    Color playerColor;

    //box2d
    b2Body* physicsBody;
    b2World* world;

    bool applyForce;
    int forceFrames;
    b2Vec2 forceDirection;

    void createPhysicsBody();
    void updateFromPhysics();
};
