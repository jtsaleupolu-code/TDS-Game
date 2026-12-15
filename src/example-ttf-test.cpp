#include <engine.h>
#include <iostream>
#include <memory>
#include <string>

#include <Player.h>
#include <Enemy.h>

#include <Camera.h>
#include <BaseLevel.h>
#include <Weapon.h>


using namespace std;

// Swansea TTF font
Font swansea;

Player p1;
Texture PlayerTex;

Enemy e1;

Camera camera;

BaseLevel level;



float deltaCount;
int renderCount = 0;
float rendTimer = 0.0f;

int renderFrames = 0;

bool debugScreen = false;




// Initialise (called once at start)
void init() {
    setWindowTitle("Massey - Font Test");

    //SDL_HideCursor();

    // set up player ------------------------
    try {
        Transform trans(nullptr, Vec2(LOGICAL_W/2 - 30, LOGICAL_H/2 - 20), 0.0f, Vec2(60, 40));  //LOGICAL_W/2, LOGICAL_H/2

        PlayerTex = loadTexture("./assets/character/Top_Down_Survivor/rifle/move/survivor-move_rifle_0.png");
        
        /*p1.setTrans(trans);
        p1.setTex(PlayerTex);
        p1.setWeapon(std::make_unique<AssaultRifle>());
        p1.setWorldPos(Vec2(140,140));
        p1.updatePlayerBounds(Rect{140 + 15, 140 + 5, 30, 30});*/
        p1.setTransform(trans);
        p1.setSprite(PlayerTex);
        p1.setWeapon(std::make_unique<AssaultRifle>());
        p1.setWorldPosition(Vec2(140,140));
        p1.updateBounds(Rect{140 + 15, 140 + 5, 30, 30});

        Texture enemyTex = loadTexture("./assets/character/TempCharacterV2.png");
        e1.setTransform(trans);
        e1.setSprite(enemyTex);
        e1.setWorldPosition(Vec2(280, 280));
        e1.updateBounds(Rect{280 + 15, 280 + 5, 30, 30});
    } catch (const char* msg) {std::cout << "Error loading player data: " << msg;}

    // set up Level ------------------------------------------

    try {
        Texture levelTex = loadTexture("./assets/tempTiles.png");

        level.tilemap.setTileSet(levelTex);
        level.Load("./assets/BasicTileMap2.csv");
        level.tilemap.setDefaultTileDef();
    } catch (const char* msg) {std::cout << "Error loading Level data: " << msg;}
    


    swansea = loadFont("./assets/fonts/Swansea.ttf");
}

// Update Game
void update(float dt) {
    // update player rotation, worldPos,...
    //p1.playerController(camera, level, dt);
    p1.PlayerController(camera, level, dt);

    e1.EnemyController(camera, p1, level, dt);

    // update camera position
    camera.Follow(p1.getWorldPosition(), dt);

    level.Update(dt);

    deltaCount = dt;

    rendTimer += dt;

    if (keyReleasedThisFrame(KEY_F3)) {
        if (debugScreen) {debugScreen = false;} else {debugScreen = true;}
    }

    // update level
    
    
}

// Render Game
void render(float lag) {
    clear(0,0,0);

    // render level
    level.Render(camera, debugScreen);

    // render player
    //p1.renderPlayer(camera, debugScreen);
    p1.render(camera, debugScreen);

    e1.render(camera, debugScreen);



    // debug screen display
    if (debugScreen) {
        char pos[200];
        sprintf(pos, "PlayerPosition   : %f %f", p1.getWorldPosition().x, p1.getWorldPosition().y);
        drawText(10, 10, pos, 255, 255, 255, 255);
        char camPos[200];
        sprintf(camPos, "CamPosition      : %f %f", camera.getPosition().x, camera.getPosition().y);
        drawText(10, 20, camPos, 255,255,255,255);

        float fpsTimer = 0.0f;
        int frameCount = 0;
        float currentFPS = 0.0f;

        char fps[200];
        sprintf(fps, "FPS: %f", (1.0f / deltaCount));
        drawText(10,40,fps,255,255,255,255);

        renderCount++;
        char renderHtz[200];
        sprintf(renderHtz, "renderTiming: %i\n", renderFrames);
        drawText(10,50,renderHtz,255,255,255,255);
        if (rendTimer >= 1.0f) {
            
            renderFrames = renderCount;
            renderCount = 0;
            rendTimer = 0.0f;
        }
    }
    
    
    
}

// Close the Game
void close() {

}