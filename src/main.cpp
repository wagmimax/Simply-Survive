#include "raylib.h"
#include "box2d.h"
#include "Player.h"
#include "enemies.h"
#include "Powers.h"
#include "levelhandler.h"
#include "difficultyhandler.h"
#include<iostream>

typedef enum Gamescreen{LOGO = 0, TITLE, MAIN, END}Gamescreen;

b2World* world;

//for debugging
void DrawPhysicsBodyHitbox(b2Body* body, float scale) {
    for (b2Fixture* f = body->GetFixtureList(); f; f = f->GetNext()) {
        b2PolygonShape* shape = (b2PolygonShape*)f->GetShape();
        int vertexCount = shape->m_count;
        b2Vec2 vertices[b2_maxPolygonVertices];

        // Transform and scale the vertices for rendering
        for (int i = 0; i < vertexCount; i++) {
            vertices[i] = body->GetWorldPoint(shape->m_vertices[i]);
            vertices[i].x *= scale;
            vertices[i].y *= scale;
        }

        // Draw the shape using Raylib
        for (int i = 0; i < vertexCount; i++) {
            b2Vec2 v1 = vertices[i];
            b2Vec2 v2 = vertices[(i + 1) % vertexCount]; // Connect to the next vertex, loop back at the end

            DrawLine(v1.x, v1.y, v2.x, v2.y, RED); // Draw edge in red
        }
    }
}

void InitPhysics()
{
    b2Vec2 gravity(0.0f, 0.0f);

    world = new b2World(gravity);
}

void CleanupPhysics()
{
    delete world;
}

void UpdatePhysics(float timeStep) {
    const int32 velocityIterations = 6;
    const int32 positionIterations = 2;
    world->Step(timeStep, velocityIterations, positionIterations);
}

//no idea about this. all you have to know is this tracks when the player collides
class MyContactListener : public b2ContactListener {
public:
    MyContactListener(Player* player) : player(player) {}

    void BeginContact(b2Contact* contact) override {
        // Get the fixtures from the contact
        b2Fixture* fixtureA = contact->GetFixtureA();
        b2Fixture* fixtureB = contact->GetFixtureB();
        
        // Get the user data from the bodies
        uintptr_t userDataA = fixtureA->GetBody()->GetUserData().pointer;
        uintptr_t userDataB = fixtureB->GetBody()->GetUserData().pointer;

        // Assuming player is identified by userData == 777
        int playerIdentifier = 777;

        // Cast userData back to int pointer and compare
        int* idA = reinterpret_cast<int*>(userDataA);
        int* idB = reinterpret_cast<int*>(userDataB);

        // Check if one of the bodies is the player
        if ((idA && *idA == playerIdentifier) || (idB && *idB == playerIdentifier)) {
            
            // Decrease player's health
            if (idA && *idA == playerIdentifier) {
                    player->takeDamage();
            }
            if (idB && *idB == playerIdentifier) {
                    player->takeDamage();
            }
        }
    }

    void EndContact(b2Contact* contact) override {
        // Handle collision end
    }

private:
    Player* player; // Reference to the Player instance
};


int main(void)
{
    const int screenWidth = 1920;
    const int screenHeight = 1080;

    Gamescreen currentScreen = LOGO;

    InitWindow(screenWidth, screenHeight, "Simply Survive");

    SetTargetFPS(144); //game will run at 144 fps
    ToggleFullscreen();

    Texture2D backgroundTexture = LoadTexture("../textures/background.png");

    Player player;
    DifficultyHandler difficultyhandler;

    Littleone littleone;
    Stalker stalker;
    Bloat bloat;
    Corpse corpse;

    swipe swipePower;
    octoShot octoShotPower;
    shadowBeam shadowBeamPower;
    lichPool lichPoolPower;
    eldritchBlast eldritchBlastPower;
    shuriken shurikenPower;
    flurry flurryPower;

    Levelhandler levelhandler;
    float currentBarWidth;
    float currentBarWidthHealth;

    Camera2D camera;
    camera.offset = { screenWidth/2, screenHeight/2 };
    camera.rotation = 0.0f;
    camera.zoom = 2.5f;
    float visibleWidth = screenWidth / camera.zoom;
    float visibleHeight = screenHeight / camera.zoom;
    float minX = 0 + visibleWidth / 2;
    float maxX = 1920 - visibleWidth / 2;
    float minY = 0 + visibleHeight / 2;
    float maxY = 1080 - visibleHeight / 2;

    // Initialize the physics world and set up the contact listener
    InitPhysics();
    player.world = world;
    player.createPhysicsBody(); 

    // Allocate and set player ID as user data
    int* playerID = new int(777); //NOTE: dont touch ANY of this, no idea and dont want to know
    player.physicsBody->GetUserData().pointer = reinterpret_cast<uintptr_t>(playerID);

    // Create the contact listener with a reference to the player
    MyContactListener contactListener(&player);
    world->SetContactListener(&contactListener);

    littleone.world = world;
    stalker.world = world;
    bloat.world = world;
    corpse.world = world;

    //timers
    int octoShotTimer = 0;
    float gameTime = 0;
    float logoTimer = 0;

    //main game loop
    while (!WindowShouldClose())
    {
        switch(currentScreen)
        {
            case LOGO:
            {
                logoTimer += GetFrameTime();
                if(logoTimer >= 2.5)
                    currentScreen = TITLE;
            }break;
            case TITLE:
            {
                if(IsKeyPressed(KEY_SPACE))
                    currentScreen = MAIN;
            }break;
            case MAIN:
            {   
                if(!levelhandler.upgradeScreen)
                {
                    UpdatePhysics(GetFrameTime());
                    gameTime += GetFrameTime();
                    difficultyhandler.handleDifficulty(gameTime, littleone, corpse, bloat, stalker);

                //player control
                player.move(GetFrameTime());
                player.updateFromPhysics();
                player.updateInvincibility();
                player.regenHealth();
                player.barX = player.position.x - 6;
                player.barY = player.position.y + 23;
                currentBarWidthHealth = ((float)player.currentHealth / (float)player.maxHealth) * player.barWidth;
                if(player.currentHealth <= 0) currentScreen = END;

                //gem drops and XP bar
                levelhandler.gemCollisionListener(player.body);
                levelhandler.barX = player.position.x - 6;
                levelhandler.barY = player.position.y + 28;
                currentBarWidth = ((float)levelhandler.currentXP / (float)levelhandler.neededXP) * levelhandler.barWidth;

                //camera
                Vector2 targetPosition = {player.position.x + player.body.width / 2, player.position.y + player.body.height / 2};
                // Smoothly move the camera towards the target position
                camera.target.x += (targetPosition.x - camera.target.x) * 0.05f;
                camera.target.y += (targetPosition.y - camera.target.y) * 0.05f;
                // Clamp the camera's position after smoothing
                camera.target.x = fminf(fmaxf(camera.target.x, minX), maxX);
                camera.target.y = fminf(fmaxf(camera.target.y, minY), maxY);
                

                //littleone control
                littleone.spawn(player.position.x, player.position.y);
                littleone.move(player.position.x, player.position.y, player.body.width, player.body.height);
                littleone.updateFromPhysics();
                littleone.checkHealth(levelhandler.gems);
                for (int i = 0; i < littleone.physicsBody.size(); i++) {
                littleone.physicsBody[i]->GetUserData().pointer = reinterpret_cast<uintptr_t>(&littleone);
                }

                //stalker control
                stalker.spawn(player.position.x, player.position.y);
                stalker.updateFromPhysics();
                stalker.checkHealth(levelhandler.gems);
                for (int i = 0; i < stalker.physicsBody.size(); i++) {
                stalker.physicsBody[i]->GetUserData().pointer = reinterpret_cast<uintptr_t>(&stalker);
                }

                //bloat control
                bloat.spawn(player.position.x, player.position.y);
                bloat.move(player.position.x, player.position.y, player.body.width, player.body.height);
                bloat.updateFromPhysics();
                bloat.checkHealth(levelhandler.gems);
                bloat.checkCollisionPlayer(player);
                for (int i = 0; i < bloat.physicsBody.size(); i++) {
                bloat.physicsBody[i]->GetUserData().pointer = reinterpret_cast<uintptr_t>(&bloat);
                }

                //corpse control
                corpse.spawn(player.position.x, player.position.y);
                corpse.move(player.position.x, player.position.y, player.body.width, player.body.height);
                corpse.updateFromPhysics();
                corpse.checkHealth(levelhandler.gems);
                for (int i = 0; i < corpse.physicsBody.size(); i++) {
                corpse.physicsBody[i]->GetUserData().pointer = reinterpret_cast<uintptr_t>(&corpse);
                }
                }

            }break;
            case END:
            {

            }break;
        }

        BeginDrawing();

            switch(currentScreen)
        {
            case LOGO:
            {
                ClearBackground(RAYWHITE);
                DrawText("KULAK PRODUCTIONS", screenWidth/2 - MeasureText("KULAK PRODUCTIONS", 50)/2, screenHeight/2, 50, RED);
            }break;
            case TITLE:
            {
                DrawTexture(backgroundTexture, 0, 0, WHITE);
                DrawText("PRESS SPACE TO PLAY", screenWidth/2 - MeasureText("PRESS SPACE TO PLAY", 50)/2, screenHeight/2, 50, Color{255, 255, 255, 100});
            }break;
            case MAIN:
            {   
            BeginMode2D(camera);
                ClearBackground(DARKGRAY);
                DrawTexture(backgroundTexture, 0, 0, WHITE);
                DrawFPS(0,10);

                if(lichPoolPower.level >= 1)
                {
                    lichPoolPower.animate(Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2});
                    if(!levelhandler.upgradeScreen)
                        lichPoolPower.checkCollision(littleone, stalker, bloat, corpse, Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2});
                }

                //gems 
                for(int i = 0; i < levelhandler.gems.size(); i++)
                {
                    DrawTexture(levelhandler.texture, levelhandler.gems[i].x, levelhandler.gems[i].y, WHITE);
                }

                //littleone enemy
                for (int i = 0; i < littleone.position.size(); i++)
                {
                    // Draw each enemy
                    DrawTexture(littleone.texture, littleone.position[i].x, littleone.position[i].y, WHITE);
                }
                
                //stalker enemy
                for (int i = 0; i < stalker.position.size(); i++)
                {
                    // Determine the direction the stalker should face
                    Rectangle sourceRec = { 0, 0, (float)stalker.texture.width, (float)stalker.texture.height };
                    if(stalker.position[i].x > player.position.x)
                        sourceRec.width = -abs(stalker.texture.width);  // Face right
                    else
                        sourceRec.width = abs(stalker.texture.width); // Face left

                    // Draw the stalker with the correct orientation
                    DrawTexturePro(stalker.texture, sourceRec, 
                        { stalker.position[i].x, stalker.position[i].y, (float)stalker.texture.width, (float)stalker.texture.height }, 
                        { 0, 0 }, 0.0f, WHITE);

                    if(!levelhandler.upgradeScreen)
                    {
                        //check if stalker sees player. if not, keep moving towards player
                    if (!CheckCollisionCircleRec(stalker.position[i], stalker.sight, player.body))
                        stalker.move(player.position.x, player.position.y, player.body.width, player.body.height);
                    else
                    {
                        // Update individual stalker projectile timers
                        stalker.projectileTimer[i]++;
        
                        if (stalker.projectileTimer[i] >= 144 * 3)  // Shoot every 3 seconds
                        {
                            stalker.initProjectile(player.body, stalker.body[i]);
                            stalker.projectileTimer[i] = 0;  // Reset timer for this stalker
                        }
                    }

                    stalker.shoot();
                    stalker.projectileCollision(player);
                    }
                    
                }

                //bloat enemy
                for (int i = 0; i < bloat.position.size(); i++)
                {
                    // Draw each enemy
                    DrawTexture(bloat.texture, bloat.position[i].x, bloat.position[i].y, WHITE);
                }

                //bloat enemy
                for (int i = 0; i < corpse.position.size(); i++)
                {
                    // Draw each enemy
                    DrawTexture(corpse.texture, corpse.position[i].x, corpse.position[i].y, WHITE);
                }

                //powers

                //eldritch blast
                if(eldritchBlastPower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    eldritchBlastPower.animate(Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2}, player.currentDirection, player.playerColor);
                    eldritchBlastPower.checkCollision(littleone, corpse, bloat, stalker);
                }

                //player
                DrawTexture(player.texture, player.position.x, player.position.y, player.playerColor);

                //xp bar
                DrawRectangleLines(levelhandler.barX, levelhandler.barY, levelhandler.barWidth, levelhandler.barHeight, DARKGRAY);
                DrawRectangle(levelhandler.barX, levelhandler.barY, currentBarWidth, levelhandler.barHeight, BLUE);
                
                //health bar
                DrawRectangleLines(player.barX, player.barY, player.barWidth, player.barHeight, DARKGRAY);
                DrawRectangle(player.barX, player.barY, currentBarWidthHealth, player.barHeight, RED);

                //octo shot
                if(octoShotPower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    octoShotTimer++;

                    if(octoShotTimer == (144 * octoShotPower.timer))
                    {
                        octoShotPower.shot = false;
                        octoShotPower.initPellets(player.position, player.body);
                        octoShotTimer = 0;
                    }

                    octoShotPower.draw();
                    octoShotPower.checkCollision(littleone, stalker, bloat, corpse);
                }

                //shadow beam
                if(shadowBeamPower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    shadowBeamPower.initBeam(player.body, littleone, stalker, bloat, corpse);
                    shadowBeamPower.draw(littleone.healthbars, stalker.healthbars, bloat.healthbars, corpse.healthbars);
                }
                
                //flurry
                if(flurryPower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    flurryPower.initAngles(Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2});
                    flurryPower.draw(Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2});
                    flurryPower.checkCollision(littleone, corpse, bloat, stalker);
                }
                    

                //swipe
                if(swipePower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    swipePower.animate(player.currentDirection, player.position);
                    swipePower.checkCollision(player, littleone, corpse, bloat, stalker);
                }

                //shuriken
                if(shurikenPower.level >= 1 && !levelhandler.upgradeScreen)
                {
                    shurikenPower.rotateShuriken(Vector2{player.position.x + player.body.width/2, player.position.y + player.body.height/2});
                    shurikenPower.checkCollision(littleone, corpse, bloat, stalker);
                }

                //level up
                if(levelhandler.upgradeScreen)
                {
                    Vector2 screenCenter = { screenWidth / 2.0f, screenHeight / 2.0f };
                    Vector2 worldCenter = GetScreenToWorld2D(screenCenter, camera);

                    levelhandler.levelUp(player, octoShotPower, shadowBeamPower, swipePower, lichPoolPower, eldritchBlastPower, shurikenPower, flurryPower, worldCenter, camera);
                }

            }break;EndMode2D();
            case END:
            {
                DrawTexture(backgroundTexture, 0, 0, WHITE);
                DrawText(TextFormat("YOU SURVIVED FOR: %0.2f SECONDS", gameTime), screenWidth/2 - MeasureText(TextFormat("YOU SURVIVED FOR: %0.2f SECONDS", gameTime), 50)/2, screenHeight/2, 50, Color{255, 255, 255, 100});
            }break;
        }
        
        EndDrawing();
    }
    UnloadTexture(octoShotPower.texture);
    UnloadTexture(backgroundTexture);
    UnloadTexture(levelhandler.texture);
    UnloadTexture(stalker.texture);
    UnloadTexture(bloat.texture);
    UnloadTexture(corpse.texture);
    UnloadTexture(littleone.texture);
    UnloadTexture(player.texture);
    CloseWindow();

    return 0;
}
