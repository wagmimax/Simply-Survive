#include "Powers.h"
#include "raylib.h"
#include "box2d.h"
#include "Player.h"
#include "enemies.h"
#include "raymath.h"
#include<random>

octoShot::octoShot()
{
    texture = LoadTexture("../textures/octoShot.png");
    speed = 4.0f;
    damage = 10.0f;
    timer = 2;
    level = 0;
}

void octoShot::upgrade()
{
    level += 1;

    if(level >= 2)
    {
        damage = 15.0f;
    }
    if(level >= 3)
    {
        timer = 1.75;
    }
    if(level >= 4)
    {
        damage = 20.0f;
    }
    if(level >= 5)
    {
        timer = 1.5f;
    }
    if(level >= 6)
    {
        timer = 1.25f;
    }


    std::cout << "octoshot level: " << level << std::endl;
}

void octoShot::initPellets(Vector2 pos, Rectangle bod)
{
    if(shot == false)
    {
        direction.resize(8);
        isActive.resize(8);
        position.resize(8);

    direction[0] = {0.0f, -1.0f}; //up
    direction[1] = {0.707f, -0.707f}; //up right
    direction[2] = {1.0f, 0.0f}; //right
    direction[3] = {0.707f, 0.707f}; // down right
    direction[4] = {0.0f, 1.0f}; //down
    direction[5] = {-0.707f, 0.707f}; //down left
    direction[6] = {-1.0f, 0.0f}; //left
    direction[7] = {-0.707f, -0.707f}; //up left

    for(int i = 0; i < 8; i++)
    {
        isActive[i] = true;
        position[i] = {pos.x + (bod.width/2), pos.y + (bod.height/2)}; 
    }
        shot = true;
    }
    
}

void octoShot::draw()
{
    if(shot)
    {
       for(int i = 0; i < 8; i++)
    {
        if(isActive[i])
        {
            DrawTexture(texture, position[i].x, position[i].y, WHITE);
        }
        position[i].x += direction[i].x * speed;
        position[i].y += direction[i].y * speed;
    } 
    }
    

}

void octoShot::checkCollision(Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse)
{
    if(shot)
    {
        for(int i = 0; i < 8; i++)
    {   
        if(isActive[i])
        {
            for(int j = 0; j < littleone.position.size(); j++)
            {   
                if(CheckCollisionCircleRec(position[i], 5, littleone.body[j]))
                {
                    isActive[i] = false;
                    littleone.healthbars[j] -= damage;
                }
                    
            }
            for(int j = 0; j < stalker.position.size(); j++)
            {
                if(CheckCollisionCircleRec(position[i], 5, stalker.body[j]))
                {
                    isActive[i] = false;
                    stalker.healthbars[j] -= damage;
                }
            }
            for(int j = 0; j < bloat.position.size(); j++)
            {   
                if(CheckCollisionCircleRec(position[i], 5, bloat.body[j]))
                {
                    isActive[i] = false;
                    bloat.healthbars[j] -= damage;
                }
                    
            }
            for(int j = 0; j < corpse.position.size(); j++)
            {   
                if(CheckCollisionCircleRec(position[i], 5, corpse.body[j]))
                {
                    isActive[i] = false;
                    corpse.healthbars[j] -= damage;
                }
                    
            }
        }
        
    }
    }
    
}

shadowBeam::shadowBeam()
{
    bool isReady = false;
    damage = 2.0f;
    level = 0;
    arcs = 3;

}

void shadowBeam::upgrade()
{
    level += 1;

    if(level >= 2)
    {
        arcs = 6;
    }
    if(level >= 3)
    {
        damage = 5.0f;
    }
    if(level >= 4)
    {
        arcs = 10;
    }
    if(level >= 5)
    {
        damage = 12.5f;
    }

    std::cout << "shadow beam level: " << level << std::endl;

}

void shadowBeam::initBeam(Rectangle playerBody, Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse)
{
    if(!isReady)
    {
        int maxEnemies = arcs; // Limit the number of enemies the arc will affect
        int count = 0;      // Counter for the number of enemies added
        
        // Add little ones to the arc
        for(int i = 0; i < littleone.position.size() && count < maxEnemies; i++)
        {
            if(CheckCollisionCircleRec(Vector2{playerBody.x, playerBody.y}, 250, littleone.body[i]))
            {
                arc.push_back(Vector2{littleone.body[i].x + littleone.body[i].width/2, littleone.body[i].y + littleone.body[i].height/2});
                // Ensure index is valid
                if (i >= 0 && i < littleone.healthbars.size())
                {
                    littleonesHealthbarPos.push_back(i);
                }
                count++; // Increment the count of enemies added
            }
        }
        
        // Add corpse to the arc
        for(int i = 0; i < corpse.position.size() && count < maxEnemies; i++)
        {
            if(CheckCollisionCircleRec(Vector2{playerBody.x, playerBody.y}, 250, corpse.body[i]))
            {
                arc.push_back(Vector2{corpse.body[i].x + corpse.body[i].width/2, corpse.body[i].y + corpse.body[i].height/2});
                // Ensure index is valid
                if (i >= 0 && i < corpse.healthbars.size())
                {
                    corpseHealthbarPos.push_back(i);
                }
                count++; // Increment the count of enemies added
            }
        }

        // Add bloats to the arc
        for(int i = 0; i < bloat.position.size() && count < maxEnemies; i++)
        {
            if(CheckCollisionCircleRec(Vector2{playerBody.x, playerBody.y}, 250, bloat.body[i]))
            {
                arc.push_back(Vector2{bloat.body[i].x + bloat.body[i].width/2, bloat.body[i].y + bloat.body[i].height/2});
                // Ensure index is valid
                if (i >= 0 && i < bloat.healthbars.size())
                {
                    bloatHealthbarPos.push_back(i);
                }
                count++; // Increment the count of enemies added
            }
        }

        // Add stalkers to the arc
        for(int i = 0; i < stalker.position.size() && count < maxEnemies; i++)
        {
            if(CheckCollisionCircleRec(Vector2{playerBody.x, playerBody.y}, 250, stalker.body[i]))
            {
                arc.push_back(Vector2{stalker.body[i].x + stalker.body[i].width/2, stalker.body[i].y + stalker.body[i].height/2});
                // Ensure index is valid
                if (i >= 0 && i < stalker.healthbars.size())
                {
                    stalkerHealthbarPos.push_back(i);
                }
                count++; // Increment the count of enemies added
            }
        }

        // Ensure the arc has at least 2 points before proceeding
        if(arc.size() >= 2)
        {
            arc.insert(arc.begin(), Vector2{playerBody.x + playerBody.width/2, playerBody.y + playerBody.height/2});
            fadeControl = 175;
            isReady = true;
        }
    }   
}

//draws shadowBeam and handles health
void shadowBeam::draw(std::vector<int>& littleoneHealthbars, std::vector<int>& stalkerHealthbars, std::vector<int>& bloatHealthbars, std::vector<int>& corpseHealthbars)
{
    if(isReady && fadeControl > 0)
    {
        //draw the arc
        for(int i = 0; i < arc.size() - 1; i++)
        {
            DrawLineEx({arc[i].x, arc[i].y}, {arc[i+1].x, arc[i+1].y}, 3.0f, Color{ 112, 31, 126, fadeControl });
        }

        //deduct health from little ones
        for(int i = 0; i < littleonesHealthbarPos.size(); i++)
        {
            littleoneHealthbars[littleonesHealthbarPos[i]] -= damage;
        }

        //deduct health from stalkers
        for(int i = 0; i < stalkerHealthbarPos.size(); i++)
        {
            stalkerHealthbars[stalkerHealthbarPos[i]] -= damage;
        }

        //deduct health from bloats
        for(int i = 0; i < bloatHealthbarPos.size(); i++)
        {
            bloatHealthbars[bloatHealthbarPos[i]] -= damage;
        }

        //deduct health from corpses
        for(int i = 0; i < corpseHealthbarPos.size(); i++)
        {
            corpseHealthbars[corpseHealthbarPos[i]] -= damage;
        }

        fadeControl--;
        stalkerHealthbarPos.clear();
        littleonesHealthbarPos.clear();
        bloatHealthbarPos.clear();
        corpseHealthbarPos.clear();
        if(fadeControl <= 0)
        {
            arc.clear();
            
            isReady = false;
        }
    }
}

swipe::swipe()
{
    texture = LoadTexture("../textures/swipe2.png");
    swipeFrameWidth = texture.width / 3;
    swipeFrameHeight = texture.height / 4;
    swipeCurrentFrame = 0;
    swipeFrameTime = 0.025f; // Time per frame in seconds
    swipeFrameCounter = 0.0f;
    onCooldown = true;
    damage = 7.5f;
    force = 1.0f;
    cooldownTimer = 300;
    level = 1;
    timer = 0;
    swipeProcessed = false;
}

void swipe::upgrade()
{
    level += 1;

    if(level >= 2)
    {
        cooldownTimer = 250;
        force = 1.5;
    }
    if(level >= 3)
    {
        damage = 10.0f;
    }
    if(level >= 4)
    {
        cooldownTimer = 200;
        force = 2.0;
    }
    if(level >= 5)
    {   
        cooldownTimer = 150;
        force = 3.0f;
    }
    if(level >= 6)
    {
        damage = 25.0f;
    }

    std::cout << "swipe level: " << level << std::endl;
}

void swipe::animate(char playerDirection, Vector2 playerPos)
{
    static bool positionInitialized = false; // Flag to check if position is initialized
    static char initialDirection; // Store the initial direction of the swipe

    if (!onCooldown)
    {
        if (!positionInitialized)
        {
            // Store the initial position and direction when the swipe starts
            initialDirection = playerDirection;

            if (initialDirection == 'L')
            {
                swipePos.x = playerPos.x - swipeFrameWidth;
                swipePos.y = playerPos.y - swipeFrameHeight / 2;
            }
            else if (initialDirection == 'R')
            {
                swipePos.x = playerPos.x + 6;
                swipePos.y = playerPos.y - swipeFrameHeight / 2;
            }

            positionInitialized = true; // Mark position as initialized
        }

        // Swipe animation
        swipeFrameCounter += GetFrameTime();
        if (swipeFrameCounter >= swipeFrameTime) {
            swipeCurrentFrame++;
            swipeFrameCounter = 0.0f;

            if (swipeCurrentFrame >= 12) { // Total frames (3 columns * 4 rows)
                onCooldown = true;
                swipeCurrentFrame = 11; // Set to the last frame to prevent it from resetting to 0
            }
        }

        // Only draw if the animation hasn't completed
        if (swipeCurrentFrame < 12) {
            // Calculate the source rectangle for the current frame
            int swipeFrameX = (swipeCurrentFrame % 3) * swipeFrameWidth;
            int swipeFrameY = (swipeCurrentFrame / 3) * swipeFrameHeight;

            // Adjust swipeRec for collision detection
            swipeRec = {swipePos.x, swipePos.y, (float)swipeFrameWidth, (float)swipeFrameHeight};

            // Set up swipeSourceRec for drawing (handle flipping)
            Rectangle swipeSourceRec = { (float)swipeFrameX, (float)swipeFrameY, (initialDirection == 'R' ? -(float)swipeFrameWidth : (float)swipeFrameWidth), (float)swipeFrameHeight };
            // Draw the texture
            DrawTextureRec(texture, swipeSourceRec, swipePos, WHITE);
        }
    }

    if (onCooldown)
    {
        timer++;
        if (timer >= cooldownTimer)
        {
            onCooldown = false;
            timer = 0;
            swipeCurrentFrame = 0; // Reset only when cooldown ends
            positionInitialized = false; // Reset position flag
            swipeProcessed = false;
        }
    }
}

//checks for collisions to damage enemies and apply a push
void swipe::checkCollision(Player player, Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker)
{

    if(!onCooldown && swipeRec.x && !swipeProcessed && swipeCurrentFrame == 1) //GetFrameTime() >= swipeFrameCounter makes the swipe only damage for the first frame. might not work with fluctuating framerate
    {
        for(int i = 0; i < littleone.position.size(); i++)
        {
            if(CheckCollisionRecs(swipeRec, littleone.body[i]))
            {
                littleone.healthbars[i] -= damage;

                // Get the position of the bloat and the player
                b2Vec2 littleonePosition = littleone.physicsBody[i]->GetPosition();
                b2Vec2 playerPosition = player.physicsBody->GetPosition();

                // Calculate the direction from the bloat to the player
                b2Vec2 direction = littleonePosition - playerPosition;
                float length = direction.Length();

                // Normalize the direction vector
                if (length != 0)
                {
                    direction.Normalize();
                }

                direction.x *= force * 4;
                direction.y *= force * 4;

                // Set up to apply force over time
                littleone.physicsBody[i]->ApplyForceToCenter(direction, true);
            }
        }
        for(int i = 0; i < corpse.position.size(); i++)
        {
            if(CheckCollisionRecs(swipeRec, corpse.body[i]))
            {
                corpse.healthbars[i] -= damage;

                // Get the position of the bloat and the player
                b2Vec2 corpsePosition = corpse.physicsBody[i]->GetPosition();
                b2Vec2 playerPosition = player.physicsBody->GetPosition();

                // Calculate the direction from the bloat to the player
                b2Vec2 direction = corpsePosition - playerPosition;
                float length = direction.Length();

                // Normalize the direction vector
                if (length != 0)
                {
                    direction.Normalize();
                }


                direction.x *= force * 16;
                direction.y *= force * 16;

                // Set up to apply force over time
                corpse.physicsBody[i]->ApplyForceToCenter(direction, true);
            }
        }
        for(int i = 0; i < bloat.position.size(); i++)
        {
            if(CheckCollisionRecs(swipeRec, bloat.body[i]))
            {

                bloat.healthbars[i] -= damage;

                // Get the position of the bloat and the player
                b2Vec2 bloatPosition = bloat.physicsBody[i]->GetPosition();
                b2Vec2 playerPosition = player.physicsBody->GetPosition();

                // Calculate the direction from the bloat to the player
                b2Vec2 direction = bloatPosition - playerPosition;
                float length = direction.Length();

                // Normalize the direction vector
                if (length != 0)
                {
                    direction.Normalize();
                }

                //these fatties are pretty hard to move
                direction.x *= force * 150;
                direction.y *= force * 150;

                // Set up to apply force over time
                bloat.physicsBody[i]->ApplyForceToCenter(direction, true);
            }
        }
        for(int i = 0; i < stalker.position.size(); i++)
        {    
            if(CheckCollisionRecs(swipeRec, stalker.body[i]))
            {
                stalker.healthbars[i] -= damage;

                // Get the position of the bloat and the player
                b2Vec2 stalkerPosition = stalker.physicsBody[i]->GetPosition();
                b2Vec2 playerPosition = player.physicsBody->GetPosition();

                // Calculate the direction from the bloat to the player
                b2Vec2 direction = stalkerPosition - playerPosition;
                float length = direction.Length();

                // Normalize the direction vector
                if (length != 0)
                {
                    direction.Normalize();
                }

                direction.x *= force * 20;
                direction.y *= force * 20;

                // Set up to apply force over time
                stalker.physicsBody[i]->ApplyForceToCenter(direction, true);
            }
        }  
    swipeProcessed = true;
    }
}


lichPool::lichPool()
{
    texture = LoadTexture("../textures/lichpool.png");
    poolFrameWidth = texture.width / 3;
    poolFrameHeight = texture.height / 4;
    poolCurrentFrame = 0;
    poolFrameTime = 0.075f; // Time per frame in seconds
    poolFrameCounter = 0.0f;
    level = 0;
    damage = 1.5f;
    frameCooldown = false;
    frameCooldownTimer = 0;
    onCooldown = false;
    cooldownTimer = 0;
    cooldown = 0.20;
    radius = 64;
}

void lichPool::upgrade()
{
    level += 1;

    if(level >= 2)
        damage = 2.0f;
    if(level >= 3)
        cooldown = 0.15f;
    if(level >= 4)
        damage = 3.0f;
    if(level >= 5)
    {
        texture = LoadTexture("../textures/lichpool2.png");
        radius = 128;
        poolFrameWidth = texture.width / 3;
        poolFrameHeight = texture.height / 4;
    }
}

void lichPool::animate(Vector2 playerCenter)
{   
    if(!frameCooldown)
    {
        poolFrameCounter += GetFrameTime();
        if (poolFrameCounter >= poolFrameTime) {
            poolCurrentFrame++;
            poolFrameCounter = 0.0f;

            if (poolCurrentFrame >= 12) { // Total frames (3 columns * 4 rows)
                frameCooldown = true;
                poolCurrentFrame = 11;
            }
        }
    }
    
    if(frameCooldown)
    {
        frameCooldownTimer += GetFrameTime();
        if(frameCooldownTimer > 2.5) //wait around 2.5 seconds until playing the animation again
        {
            frameCooldownTimer = 0;
            frameCooldown = false;
            poolCurrentFrame = 0;
        }
    }

    // Calculate the source rectangle for the current frame
    int poolFrameX = (poolCurrentFrame % 3) * poolFrameWidth;
    int poolFrameY = (poolCurrentFrame / 3) * poolFrameHeight;

    // Set up swipeSourceRec for drawing (handle flipping)
    Rectangle poolSourceRec = { (float)poolFrameX, (float)poolFrameY, (float)poolFrameWidth, (float)poolFrameHeight };
    poolPos.x = playerCenter.x - poolFrameWidth/2;
    poolPos.y = playerCenter.y - poolFrameHeight/2;
    // Draw the texture
    DrawTextureRec(texture, poolSourceRec, poolPos, Color{255, 255, 255, 125});

}

void lichPool::checkCollision(Littleone& littleone, Stalker& stalker, Bloat& bloat, Corpse& corpse, Vector2 playerCenter)
{
    if(!onCooldown)
    {
    for(int i = 0; i < littleone.position.size(); i++)
    {
        if(CheckCollisionCircleRec(playerCenter, radius, littleone.body[i]))
            littleone.healthbars[i] -= damage;
    }
    for(int i = 0; i < corpse.position.size(); i++)
    {
        if(CheckCollisionCircleRec(playerCenter, radius, corpse.body[i]))
            corpse.healthbars[i] -= damage;
    }
    for(int i = 0; i < bloat.position.size(); i++)
    {
        if(CheckCollisionCircleRec(playerCenter, radius, bloat.body[i]))
            bloat.healthbars[i] -= damage;
    }
    for(int i = 0; i < stalker.position.size(); i++)
    {
        if(CheckCollisionCircleRec(playerCenter, radius, stalker.body[i]))
            stalker.healthbars[i] -= damage;
    }
    onCooldown = true;
    }

    //control how often the pool does damage
    if(onCooldown)
    {
        cooldownTimer += GetFrameTime();

        if(cooldownTimer >= cooldown)
        {
            cooldownTimer = 0;
            onCooldown = false;
        }
    }
}

eldritchBlast::eldritchBlast()
{
    level = 0;
    damage = 1.0f;

    blastThickness = 18;
    blastReady = false;
    fadeControl = 255;

    cooldownTimer = 0;
    cooldown = 20.0f;
    onCooldown = false;

    blastColor = {0, 0, 0, 255};
}

void eldritchBlast::upgrade()
{
    level += 1;

    if(level >= 2)
        blastThickness = 36;
    if(level >= 3)
        cooldown = 17.5;
    if(level >= 4)
        blastThickness = 54;
    if(level >= 5)
        cooldown = 15.0f;
    if(level >= 6)
        blastThickness = 72;
}

void eldritchBlast::animate(Vector2 playerCenter, char currentDirection, Color& playerColor)
{   
    if(onCooldown)
    {
        cooldownTimer += GetFrameTime();

        if(cooldownTimer >= cooldown)
        {
            cooldownTimer = 0;
            onCooldown = false;
        }
    }

    // Animate player turning black before shooting the blast
    if(!blastReady && !onCooldown)
    {
        blastPosStart = playerCenter;
        blastPosEnd = playerCenter;
        
        blastHitbox.y = playerCenter.y - 9 - ((blastThickness - 18)/2);;
        blastHitbox.x = playerCenter.x - 3;
        blastHitbox.width = 0;
        blastHitbox.height = blastThickness;

        if(currentDirection == 'L')
            beamSpeed = -4;
        if(currentDirection == 'R')
            beamSpeed = 4;

        playerColor = {static_cast<unsigned char>(fadeControl), static_cast<unsigned char>(fadeControl), static_cast<unsigned char>(fadeControl), 255};
        fadeControl--;

        if(fadeControl <= 0)
        {   
            fadeControl = 255;
            playerColor = {255, 255, 255, 255};
            blastReady = true;
        }
        
    }
    
    // Shoot the blast
    if(blastReady)
    {
        DrawLineEx(blastPosStart, blastPosEnd, blastThickness, blastColor);   
        blastPosEnd.x += beamSpeed;

        //control the hitbox rec aswell
        if(beamSpeed > 0)
            blastHitbox.width = blastPosEnd.x - blastPosStart.x;
        else
        {
            blastHitbox.x = blastPosEnd.x;
            blastHitbox.width = blastPosStart.x - blastPosEnd.x;
        }

        if(blastPosEnd.x >= blastPosStart.x + 1500 || blastPosEnd.x <= blastPosStart.x - 1500)
        {
            blastColor.a--;

            if(blastColor.a <= 0)
            {
                blastColor.a = 255;
                blastReady = false;
                onCooldown = true;
            }
        }
    }
}

void eldritchBlast::checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker)
{   
    if(blastReady)
    {
    for(int i = 0; i < littleone.position.size(); i++)
    {
        if(CheckCollisionRecs(blastHitbox, littleone.body[i]))
            littleone.healthbars[i] -= damage;
    }
    for(int i = 0; i < corpse.position.size(); i++)
    {
        if(CheckCollisionRecs(blastHitbox, corpse.body[i]))
            corpse.healthbars[i] -= damage;
    }
    for(int i = 0; i < bloat.position.size(); i++)
    {
        if(CheckCollisionRecs(blastHitbox, bloat.body[i]))
            bloat.healthbars[i] -= damage;
    }
    for(int i = 0; i < stalker.position.size(); i++)
    {
        if(CheckCollisionRecs(blastHitbox, stalker.body[i]))
            stalker.healthbars[i] -= damage;
    }
    }
}

shuriken::shuriken()
{
    texture = LoadTexture("../textures/shuriken.png");
    damage = 1;
    level = 0;
    amount = 1; // Set the amount of shurikens

    cooldown = false;
    tickrate = 0.02;
    tickrateTimer = 0;


    currentAngles.resize(amount);
    circlePositions.resize(amount);

    // Initialize angles evenly spaced around the player
    for(int i = 0; i < amount; i++)
    {
        currentAngles[i] = (2 * PI / amount) * i;
    }
}

void shuriken::upgrade()
{
    level += 1;

    if(level >= 2)
    {
        damage = 1.5f;
    }
    if(level >= 3)
    {
        updateShurikens(2);
    }
    if(level >= 4)
    {
        tickrate = 0.01;
    }
    if(level >= 5)
    {
        damage = 3.0f;
    }
    if(level >= 6)
    {
        updateShurikens(3);
    }
}

void shuriken::rotateShuriken(Vector2 playerCenter)
{
    float orbitRadius = 200.0f;   // Distance from player to circle
    float orbitSpeed = 0.02f;     // Speed of orbit

    

    for(int i = 0; i < amount; i++)
    {
        // Calculate the relative position based on the current angle
        Vector2 relativePosition = { orbitRadius * cosf(currentAngles[i]), orbitRadius * sinf(currentAngles[i]) };

        // Update the angle for the next frame
        currentAngles[i] += orbitSpeed;

        // Ensure the angle stays within 0 to 2π for easier management
        if (currentAngles[i] > 2 * PI) currentAngles[i] -= 2 * PI;

        // Calculate the new position by adding the relative position to the player's center
        circlePositions[i] = { playerCenter.x + relativePosition.x, playerCenter.y + relativePosition.y };

        // Define the source and destination rectangles for drawing
        Rectangle sourceRec = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
        Rectangle destRec = { circlePositions[i].x, circlePositions[i].y, (float)texture.width, (float)texture.height };

        // Define the origin for rotation (center of the texture)
        Vector2 origin = { (float)texture.width / 2, (float)texture.height / 2 };

        // Draw the texture, rotating around its center
        DrawTexturePro(texture, sourceRec, destRec, origin, (currentAngles[i] * RAD2DEG) * 10, WHITE);
    }
}

void shuriken::checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker)
{
    if(!cooldown)
    {
    for(int i = 0; i < amount; i++)
    {
        for(size_t j = 0; j < littleone.position.size(); j++)
        {
            if(CheckCollisionCircleRec(circlePositions[i], 20, littleone.body[j]))
                littleone.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < corpse.position.size(); j++)
        {
            if(CheckCollisionCircleRec(circlePositions[i], 20, corpse.body[j]))
                corpse.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < bloat.position.size(); j++)
        {
            if(CheckCollisionCircleRec(circlePositions[i], 20, bloat.body[j]))
                bloat.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < stalker.position.size(); j++)
        {
            if(CheckCollisionCircleRec(circlePositions[i], 20, stalker.body[j]))
                stalker.healthbars[j] -= damage;
        }
    }
    cooldown = true;
    }

    if(cooldown)
    {
        tickrateTimer += GetFrameTime();
        if(tickrateTimer > tickrate)
        {
            tickrateTimer = 0;
            cooldown = false;
        }
    }
}

void shuriken::updateShurikens(int newAmount)
{
    if(newAmount > amount)
    {
        amount = newAmount;
        currentAngles.resize(amount);
        circlePositions.resize(amount);

        // Initialize angles evenly spaced around the player
        for(int i = 0; i < amount; i++)
        {
            currentAngles[i] = (2 * PI / amount) * i;
        } 
    }
}

flurry::flurry()
{
    texture = LoadTexture("../textures/knife.png");
    flurryOffset = 5;
    cooldown = false;
    cooldownTimer = 0;
    tickrate = 0.03;
    level = 0;
    damage = 1;
    initCooldown = false;
    initTimer = 0;
    initCooldownTime = 3;
}

void flurry::upgrade()
{
    level += 1;

    if(level >= 2)
    {
        flurryOffset = 10;
    }
    if(level >= 3)
    {
        initCooldownTime = 2.5f;
    }
    if(level >= 4)
    {
        damage = 2.5f;
    }
    if(level >= 5)
    {
        tickrate = 0.02f;
    }
    if(level >= 6)
    {
        flurryOffset = 15;
    }
    if(level >= 7)
    {
        initCooldownTime = 1.5f;
    }
    if(level >= 8)
    {
        damage = 4.0f;
    }
    if(level >= 9)
    {
        flurryOffset = 20;
    }
    if(level >= 10)
    {
        damage = 7.5;
    }
}

Vector2 flurry::calculateDirectionVector(float angle)
{
    // Convert angle to radians
    float radian = angle * (PI / 180.0f);
    
    // Calculate the direction vector using cosine and sine
    Vector2 direction;
    direction.x = cos(radian);
    direction.y = sin(radian);
    
    return direction;
}

float flurry::calculateRotationAngle(Vector2 direction) {
    float angle = atan2(direction.y, direction.x) * (180.0f / PI);
    return angle;
}

void flurry::draw(Vector2 playerCenter)
{
    std::random_device rd;
    std::uniform_int_distribution<int> randAngle(0, 360);

    for(int i = 0; i < angles.size(); i++)
    {
        DrawTextureEx(texture, positions[i], calculateRotationAngle(directions[i]), 1.0f, WHITE);

        if(flurryTimer[i] > flurryOffset)
        {
            positions[i].x += directions[i].x * 2;
            positions[i].y += directions[i].y * 2;
        }
        
        flurryTimer[i] += GetFrameTime() * 25.0f;
    }
}

void flurry::initAngles(Vector2 playerCenter)
{
    if(!initCooldown)
    {
    std::random_device rd;
    std::uniform_int_distribution<int> randAngle(0, 360);

    angle = randAngle(rd);

    for(int i = 0; i < flurryOffset; i++)
    {
        angles.push_back(angle + (i * 5));
        directions.push_back(calculateDirectionVector(angle + (i * 5)));
        positions.push_back(playerCenter);

        flurryTimer.push_back(i);
    }
    initCooldown = true;
    }

    if(initCooldown)
    {
        initTimer += GetFrameTime();
        if(initTimer > initCooldownTime)
        {
            initTimer = 0;
            initCooldown = false;
        }
    }
    
}

void flurry::checkCollision(Littleone& littleone, Corpse& corpse, Bloat& bloat, Stalker& stalker)
{
    if(!cooldown)
    {
    for(int i = 0; i < positions.size(); i++)
    {
        for(size_t j = 0; j < littleone.position.size(); j++)
        {
            if(CheckCollisionCircleRec(positions[i], 9, littleone.body[j]))
                littleone.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < corpse.position.size(); j++)
        {
            if(CheckCollisionCircleRec(positions[i], 9, corpse.body[j]))
                corpse.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < bloat.position.size(); j++)
        {
            if(CheckCollisionCircleRec(positions[i], 9, bloat.body[j]))
                bloat.healthbars[j] -= damage;
        }
        for(size_t j = 0; j < stalker.position.size(); j++)
        {
            if(CheckCollisionCircleRec(positions[i], 9, stalker.body[j]))
                stalker.healthbars[j] -= damage;
        }
    }
    cooldown = true;
    }

    if(cooldown)
    {
        cooldownTimer += GetFrameTime();
        if(cooldownTimer > tickrate)
        {
            cooldownTimer = 0;
            cooldown = false;
        }
    }

    //check if knives go out of the map. remove them from vector to stop them from being draw if so
    for(int i = 0; i < positions.size(); i++)
    {
        if(positions[i].x > 2000 || positions[i].x < -10 || positions[i].y > 1100 || positions[i].y < -10)
        {
            positions.erase(positions.begin() + i);
            directions.erase(directions.begin() + i);
            angles.erase(angles.begin() + i);
            flurryTimer.erase(flurryTimer.begin() + i);
        }
    }
}