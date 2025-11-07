#include "enemies.h"
#include "raylib.h"
#include "box2d.h"
#include "Player.h"
#include "difficultyhandler.h"
#include<iostream>
#include<vector>
#include<random>

void enemies::move(float playerX, float playerY, float playerWidth, float playerHeight)
{

    float playerCenterX = playerX + playerWidth / 2;
    float playerCenterY = playerY + playerHeight / 2;
    // Calculate the center points of the enemy and the player
    for(int i = 0; i < position.size(); i++)
    {
        float enemyCenterX = position[i].x + body[i].width / 2;
        float enemyCenterY = position[i].y + body[i].height / 2;
        // Calculate the direction vector from the enemy to the player
        
        Vector2 direction = {playerCenterX - enemyCenterX, playerCenterY - enemyCenterY};

        // Normalize the direction vector
        float length = sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length != 0)
        {
            direction.x /= length;
            direction.y /= length;
        }

        if (physicsBody[i])
        {
        b2Vec2 force(direction.x * speed, direction.y * speed);
        physicsBody[i]->SetLinearVelocity(force);
        }
    }
    
}


Vector2 getRandomizedTarget(Vector2 playerPosition) {
    std::random_device rd;
    std::uniform_real_distribution<float> offsetDist(-10.0f, 10.0f); // Adjust the range as needed

    return {playerPosition.x + offsetDist(rd), playerPosition.y + offsetDist(rd)};
}

void enemies::spawn(float playerX, float playerY)
{
    if (position.size() < amount)
    {
        std::random_device rd;
        std::uniform_int_distribution<int> screenSide(1, 4); // Pick a side of the screen

        int xaxis, yaxis;
        int side = screenSide(rd);
        switch(side)
        {
            case 1: // Spawn at the top
            {
                std::uniform_int_distribution<int> axisDist(playerX - 600, playerX + 600); // Adjust range based on screen size
                xaxis = axisDist(rd);
                yaxis = playerY - 400; // Spawn above the screen
            } break;
            case 2: // Spawn at the bottom
            {
                std::uniform_int_distribution<int> axisDist(playerX - 600, playerX + 600);
                xaxis = axisDist(rd);
                yaxis = playerY + 400; // Spawn below the screen
            } break;
            case 3: // Spawn on the left
            {
                std::uniform_int_distribution<int> axisDist(playerY - 400, playerY + 400);
                xaxis = playerX - 600; // Spawn to the left
                yaxis = axisDist(rd);
            } break;
            case 4: // Spawn on the right
            {
                std::uniform_int_distribution<int> axisDist(playerY - 400, playerY + 400);
                xaxis = playerX + 600; // Spawn to the right
                yaxis = axisDist(rd);
            } break;
        }

        // Add a new enemy's position and body information to the vectors
        Vector2 newPosition = {xaxis, yaxis};
        position.push_back(newPosition);

        Rectangle newBody = {xaxis, yaxis, texture.width, texture.height};
        body.push_back(newBody);

        healthbars.push_back(health);
        // Create the physics body for the new enemy
        createPhysicsBody(position.size() - 1);
    }
}

void enemies::createPhysicsBody(int index) 
{
    // Define the body
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody; // Dynamic body for movement

    float centerX = (position[index].x + (texture.width/2)) / SCALE;
    float centerY = (position[index].y + (texture.height/2)) / SCALE;

    bodyDef.position.Set(centerX, centerY);
    bodyDef.fixedRotation = fixedRotation;
    physicsBody.push_back(world->CreateBody(&bodyDef));

    // Define the shape
    b2PolygonShape dynamicBox;
    dynamicBox.SetAsBox((texture.width / 2) / SCALE, (texture.height / 2) / SCALE); // Convert to Box2D units

    // Define the fixture
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &dynamicBox;
    fixtureDef.density = dens;
    fixtureDef.friction = 0.0f;
    fixtureDef.restitution = 1.0f;

    // Attach the fixture to the body
    physicsBody[index]->CreateFixture(&fixtureDef);
}

void enemies::updateFromPhysics() {
    for(int i = 0; i < position.size(); i++)
    {
        if (physicsBody[i])
        {
            b2Vec2 pos = physicsBody[i]->GetPosition();
            // Convert the Box2D position back to pixels
            float pixelPosX = pos.x * SCALE;
            float pixelPosY = pos.y * SCALE;

            // Adjust the texture's position so it's drawn centered on the physics body
            position[i].x = pixelPosX - (texture.width / 2.0f);
            position[i].y = pixelPosY - (texture.height / 2.0f);
            
            // Update the body's position too
            body[i].x = position[i].x;
            body[i].y = position[i].y;
        }
    }
}
//constantly checks if health <= 0 and erases that enemies informations
void enemies::checkHealth(std::vector<Vector2>& gems)
{

    for(int i = 0; i < healthbars.size(); i++)
    {
        if(healthbars[i] <= 0)
        {   
            gems.push_back(Vector2{position[i].x + texture.width/2, position[i].y + texture.height/2});
            body.erase(body.begin() + i);
            position.erase(position.begin() + i);
            healthbars.erase(healthbars.begin() + i);
            // Destroy the corresponding Box2D body
            if (physicsBody[i])
            {
                world->DestroyBody(physicsBody[i]);
                physicsBody.erase(physicsBody.begin() + i);
            }
        } 
    }
}

Littleone::Littleone()
{
    texture = LoadTexture("../textures/Littleone.png");
    damage = 1;
    speed = 0.70f;
    health = 1.0f;
    amount = 0;
    dens = 1;
    fixedRotation = false;
}

Stalker::Stalker()
{
    texture = LoadTexture("../textures/stalker.png");
    projectileTexture = LoadTexture("../textures/stalkerProjectile.png");
    damage = 1;
    speed = 0.50f;
    health = 3.0f;
    amount = 0;
    dens = 10;
    fixedRotation = true;
    sight = 250;
    projectileSpeed = 1.0f;
    shot = false;
}

void Stalker::move(float playerX, float playerY, float playerWidth, float playerHeight)
{
    float playerCenterX = playerX + playerWidth / 2;
    float playerCenterY = playerY + playerHeight / 2;

    // Calculate the center points of the enemy and the player
    for(int i = 0; i < position.size(); i++)
    {
        float enemyCenterX = position[i].x + body[i].width / 2;
        float enemyCenterY = position[i].y + body[i].height / 2;

        // Calculate the direction vector from the enemy to the player
        Vector2 direction = {playerCenterX - enemyCenterX, playerCenterY - enemyCenterY};

        // Calculate the distance to the player
        float distance = sqrt(direction.x * direction.x + direction.y * direction.y);

        // Only move if the enemy is outside the sight radius
        if (distance > sight)
        {
            // Normalize the direction vector
            if (distance != 0)
            {
                direction.x /= distance;
                direction.y /= distance;
            }

            if (physicsBody[i])
            {
                b2Vec2 force(direction.x * speed, direction.y * speed);
                physicsBody[i]->SetLinearVelocity(force);
            }
        }
        else
        {
            // Stop the enemy's movement if within the sight radius
            if (physicsBody[i])
            {
                physicsBody[i]->SetLinearVelocity(b2Vec2(0, 0));
            }
        }
    }
}

void Stalker::spawn(float playerX, float playerY)
{
    if (position.size() < amount)
    {
        std::random_device rd;
        std::uniform_int_distribution<int> screenSide(1, 4); // Pick a side of the screen

        int xaxis, yaxis;
        int side = screenSide(rd);
        switch(side)
        {
            case 1: // Spawn at the top
            {
                std::uniform_int_distribution<int> axisDist(playerX - 960, playerX + 960); // Adjust range based on screen size
                xaxis = axisDist(rd);
                yaxis = playerY - 1080; // Spawn above the screen
            } break;
            case 2: // Spawn at the bottom
            {
                std::uniform_int_distribution<int> axisDist(playerX - 960, playerX + 960);
                xaxis = axisDist(rd);
                yaxis = playerY + 1080; // Spawn below the screen
            } break;
            case 3: // Spawn on the left
            {
                std::uniform_int_distribution<int> axisDist(playerY - 540, playerY + 540);
                xaxis = playerX - 1920; // Spawn to the left
                yaxis = axisDist(rd);
            } break;
            case 4: // Spawn on the right
            {
                std::uniform_int_distribution<int> axisDist(playerY - 540, playerY + 540);
                xaxis = playerX + 1920; // Spawn to the right
                yaxis = axisDist(rd);
            } break;
        }

        // Add a new enemy's position and body information to the vectors
        Vector2 newPosition = {xaxis, yaxis};
        position.push_back(newPosition);

        Rectangle newBody = {xaxis, yaxis, texture.width, texture.height};
        body.push_back(newBody);

        healthbars.push_back(health);
        // Create the physics body for the new enemy
        createPhysicsBody(position.size() - 1);

        //stalker exclusive
        projectileTimer.push_back(0);
    }
}

void Stalker::checkHealth(std::vector<Vector2>& gems)
{

    for(int i = 0; i < healthbars.size(); i++)
    {
        if(healthbars[i] <= 0)
        {
            gems.push_back(Vector2{position[i].x + texture.width/2, position[i].y + texture.height/2});
            body.erase(body.begin() + i);
            position.erase(position.begin() + i);
            healthbars.erase(healthbars.begin() + i);
            projectileTimer.erase(projectileTimer.begin() + i);
            // Destroy the corresponding Box2D body
            if (physicsBody[i])
            {
                world->DestroyBody(physicsBody[i]);
                physicsBody.erase(physicsBody.begin() + i);
            }
        } 
    }
}

//prepares vectors projectiles and projectileDirections for use
void Stalker::initProjectile(Rectangle playerBody, Rectangle stalkerBody)
{
    float playerCenterX = playerBody.x + playerBody.width / 2;
    float playerCenterY = playerBody.y + playerBody.height / 2;
    
    float enemyCenterX = stalkerBody.x + stalkerBody.width / 2;
    float enemyCenterY = stalkerBody.y + stalkerBody.height / 2;

    Vector2 direction = {playerCenterX - enemyCenterX, playerCenterY - enemyCenterY};

    // Normalize the direction vector
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length != 0)
    {
        direction.x /= length;
        direction.y /= length;
    }

    projectiles.push_back(Vector2{enemyCenterX, enemyCenterY});
    projectileDirections.push_back(Vector2{direction.x, direction.y});

}

//draws stalker projectiles
void Stalker::shoot()
{
    if(projectiles.size() > 0)
    {
        for(int i = 0; i < projectiles.size(); i++)
        {
            DrawTexture(projectileTexture, projectiles[i].x, projectiles[i].y, WHITE);
            projectiles[i].x += projectileDirections[i].x * projectileSpeed;
            projectiles[i].y += projectileDirections[i].y * projectileSpeed;
        }
    }
}

void Stalker::projectileCollision(Player& player)
{
    for(int i = 0; i < projectiles.size(); i++)
    {
        bool erased = false;
        if(CheckCollisionCircleRec(Vector2{projectiles[i].x, projectiles[i].y}, 5, player.body))
        {
            projectiles.erase(projectiles.begin() + i);
            projectileDirections.erase(projectileDirections.begin() + i);
            projectileTimer.erase(projectileTimer.begin() + i);
            erased = true;
            player.takeDamage();
        }
        if(projectiles[i].x >= 2000 || projectiles[i].x <= -10 || projectiles[i].y >= 1100 || projectiles[i].y <= -10)
        {
            if(!erased)
            {
                projectiles.erase(projectiles.begin() + i);
                projectileDirections.erase(projectileDirections.begin() + i);
                projectileTimer.erase(projectileTimer.begin() + i);
            }
        }
    }
}

Corpse::Corpse()
{
    texture = LoadTexture("../textures/corpse.png");
    damage = 1;
    speed = 0.70f;
    health = 1.0f;
    amount = 0;
    dens = 1;
    fixedRotation = false;
}

Bloat::Bloat()
{
    texture = LoadTexture("../textures/bloat.png");
    damage = 1;
    speed = 0.70f;
    health = 3.0f;
    amount = 0;
    dens = 1;
    fixedRotation = true;
}

//checks if player collides with bloats, and pushes player if so
void Bloat::checkCollisionPlayer(Player& player)
{
    for (int i = 0; i < position.size(); i++)
    {
        if (CheckCollisionRecs(body[i], Rectangle{player.body.x - 4, player.body.y - 4, player.body.width + 8, player.body.height + 8}))
        {
            player.takeDamage();

            // Get the position of the bloat and the player
            b2Vec2 bloatPosition = physicsBody[i]->GetPosition();
            b2Vec2 playerPosition = player.physicsBody->GetPosition();

            // Calculate the direction from the bloat to the player
            b2Vec2 direction = playerPosition - bloatPosition;
            float length = direction.Length();

            // Normalize the direction vector
            if (length != 0)
            {
                direction.Normalize();
            }

            direction.x *= 1000.0f;
            direction.y *= 1000.0f;

            // Set up to apply force over time
            player.applyForce = true;
            player.forceFrames = 30; // Number of frames to apply force
            player.forceDirection = direction; // Adjust strength as needed
        }
    }
}