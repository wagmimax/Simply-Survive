#include "Player.h"
#include<math.h>


Player::Player()
{
    texture = LoadTexture("../textures/player.png");
    body.x = 500;
    body.y = 100;
    body.height = texture.height;
    body.width = texture.width;

    currentDirection = 'L';
    position.x = 960;
    position.y = 540; 

    regenRate = 1.0f;
    currentHealth = 100;
    maxHealth = 100;
    speed = 1.2f;

    applyForce = false;
    forceFrames = 0;

    isInvincible = false;
    invincibilityTimer = 0;

    //health bar
    barWidth = 18;
    barHeight = 3;

    playerColor = {255, 255, 255, 255};
}

void Player::NormalizeVector(Vector2& vector)
{
    float length = sqrt(vector.x * vector.x + vector.y * vector.y);
    if (length != 0)
    {
        vector.x /= length;
        vector.y /= length;
    }
}

void Player::move(float dt)
{
    // Reset movement vector to avoid continuous movement
    movement = {0.0f, 0.0f};

    // Update movement based on key presses
    if (IsKeyDown(KEY_W)) movement.y -= 1.0f;
    if (IsKeyDown(KEY_S)) movement.y += 1.0f;
    if (IsKeyDown(KEY_A)){
        movement.x -= 1.0f;
        currentDirection = 'L';
    } 
    if (IsKeyDown(KEY_D)){
        movement.x += 1.0f;
        currentDirection = 'R';
    } 

    //stop player when reaching border
    if(position.x <= 0 && movement.x < 0)
    {
        movement.x = 0;
    }
    if(position.x + body.width >= 1920 && movement.x > 0)
    {
        movement.x = 0;
    }
    if(position.y <= 0 && movement.y < 0)
    {
        movement.y = 0;
    }
    if(position.y + body.height >= 1080 && movement.y > 0)
    {
        movement.y = 0;
    }

    NormalizeVector(movement);

    // Apply the normalized movement vector to the player
    if (physicsBody)
    {
        // Multiply by speed and delta time
        b2Vec2 force(movement.x * speed, movement.y * speed);
        physicsBody->SetLinearVelocity(force);
    }
}

void Player::createPhysicsBody() {
    // Define the body
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody; // Dynamic body for movement

    // Set the body's position to the center of the texture
    bodyDef.position.Set((position.x + texture.width / 2.0f) / SCALE, 
                         (position.y + texture.height / 2.0f) / SCALE);
    bodyDef.angle = 0;
    bodyDef.fixedRotation = true;
    physicsBody = world->CreateBody(&bodyDef);


    // Define the shape
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox((texture.width / 2.0f) / SCALE, 
                        (texture.height / 2.0f) / SCALE); // Convert to Box2D units

    // Define the fixture
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;
    fixtureDef.density = 100.0f;
    fixtureDef.friction = 0.2f;
    fixtureDef.restitution = 1.0f;

    // Attach the fixture to the body
    physicsBody->CreateFixture(&fixtureDef);
}

void Player::updateFromPhysics() {
    if (physicsBody) {
        b2Vec2 pos = physicsBody->GetPosition();

        // Convert Box2D position back to pixel position
        position.x = (pos.x * SCALE) - (texture.width / 2.0f); 
        position.y = (pos.y * SCALE) - (texture.height / 2.0f);
        // Optionally update the bounding box if used for collision or rendering
        body.x = position.x;
        body.y = position.y;
    }
    if (applyForce && physicsBody) {
        // Apply the force
        physicsBody->ApplyForce(forceDirection, physicsBody->GetWorldCenter(), true);

        // Decrement the counter
        forceFrames--;

        // Stop applying force if the duration is over
        if (forceFrames <= 0) {
            applyForce = false;
            forceDirection.SetZero(); // Reset force direction
        }
    }
}

void Player::takeDamage()
{
    if(!isInvincible)
    {
        currentHealth -= 10;
        isInvincible = true;
    }
}

void Player::regenHealth()
{
    regenTimer++;
    if(regenTimer >= 144*10) //10 seconds per health regen
    {
        currentHealth += 5 * regenRate;
        regenTimer = 0;
        if(currentHealth >= maxHealth)
        {
            currentHealth = maxHealth;
        }
    }
}

void Player::updateInvincibility()
{
    if(isInvincible)
    {
        invincibilityTimer++;
        if(invincibilityTimer >= 72) //roughly half a second of invincibility. flawed since frame dependant
        {   
            invincibilityTimer = 0;
            isInvincible = false;
        }
    }
}