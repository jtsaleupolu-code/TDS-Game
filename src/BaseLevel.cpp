#include <BaseLevel.h>
#include <fstream>
#include <string>
#include <sstream>
#include <bits/stdc++.h>

#include <iostream>



void ProjectileManager::AddProjectile(Vec2 &worldPosition, Vec2 &forward, float projectileSpeed) {
    //printf("Adding Projectile\n");
    while (projectiles.size() > 20) {projectiles.erase(projectiles.begin());}
    Vec2 right = {-forward.y, forward.x};
    Vec2 RifleMuzzlePos = worldPosition + forward * 30.0f + right * 10.0f;
    Projectile newPro = {projectileSpeed, forward, RifleMuzzlePos, false};
    projectiles.push_back(newPro);
}

void ProjectileManager::Update(TileMap& tilemap, float dt) {
    for (Projectile& a : projectiles) {
        a.WorldPosition.x += a.forward.x * a.speed * dt;
        a.WorldPosition.y += a.forward.y * a.speed * dt;

        // check for collisions and mark them as dead
        int x = a.WorldPosition.x / 32;
        int y = a.WorldPosition.y / 32;
        if (tilemap.IsSolidAtWorldPos(x, y)) {
            a.dead = true;
        }
    }

    // remove any dead projectiles from manager
    projectiles.erase(
        std::remove_if(
            projectiles.begin(), 
            projectiles.end(), 
            [](const Projectile& p) {return p.dead;}), 
        projectiles.end());


    

    //printf("dt: %f\n", dt);
    
}



bool BaseLevel::IsBlocked(Vec2 pos) {
    //printf("in isBlock: xVal: %f, yVal: %f\n", pos.x, pos.y);
    pos.x /= 32;
    pos.y /= 32;
    return tilemap.IsSolidAtWorldPos(pos.x, pos.y);
}

bool BaseLevel::IsBlockedRect(Rect playerBounds) {
    return tilemap.IsSolid(playerBounds);
}


void BaseLevel::Load(const std::string &filename) {

    // get csv file and open
    std::ifstream file(filename); //  "./assets/BasicTileMap.csv"

    // need to catch exception for file not found
    // csv may not be loading properly
    printf("filename: %s\n", filename);
    if (!file.is_open()) {printf("csv did not open\n");}

    // set tilemap to 0 and clear
    //tilemap.tiles.clear();
    tilemap.setWidth(0);
    tilemap.setHeight(0);

    std::string line;
    std::vector<int> newTiles;

    // loop through csv and insert values into vector
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        //printf("%s", line);
        std::string cell;
        int currentWidth = 0;
        while(std::getline(ss, cell, ',')) {
            //printf(" %i ", std::stoi(cell));
            newTiles.push_back(std::stoi(cell));
            
            currentWidth++;
        }
        if (tilemap.getWidth() == 0) {tilemap.setWidth(currentWidth);}

        tilemap.setHeight(tilemap.getHeight() + 1);
    }
    tilemap.setTiles(newTiles);

    printf("\n tilemapWidth: %i   tilemapHeight: %i \n", tilemap.getWidth(), tilemap.getHeight());


}

void BaseLevel::Update(float dt) {
    projectileManager.Update(tilemap, dt);
}

// render tiles from level
void BaseLevel::Render(Camera& camera, bool debug) {
    
    // get cameras position

    int startX = camera.getPosition().x / 32;
    int startY = camera.getPosition().y / 32;

    int endX = startX + (LOGICAL_W / 32) + 2; // +2 WINDOW_WIDTH
    int endY = startY + (LOGICAL_H / 32) + 2; // +2  WINDOW_HEIGHT

    int tileCount = 0;
    
    for (int y = startY; y < endY; y++) {
        for (int x = startX; x < endX; x++) {
            if (x < 0 || y < 0) {continue;}
            if (x >= tilemap.getWidth() || y >= tilemap.getHeight()) {continue;}
            
            int tileId;
            tileId = tilemap.getTileValue(y * tilemap.getWidth() + x);
            
            float screenX = x * 32 - camera.getPosition().x;
            float screenY = y * 32 - camera.getPosition().y;

            // started on fixed texture tearing
            //int camX = (int)std::round(camera.getPosition().x);
            //int camY = (int)std::round(camera.getPosition().y);
            //int screenX = static_cast<int>(x * 32 - camX);
            //int screenY = static_cast<int>(y * 32 - camY);

            Vec2 pos = Vec2(screenX, screenY);
            
            // this render not working, might need to work on loading csv
            tilemap.getTileSet().RenderTile(tileId, pos);
            tileCount++;
        }
    }

    // render projectiles ----------------------------------
    for (Projectile a : projectileManager.projectiles) {
        //Vec2 projectileSpawn = a.WorldPosition + a.forward * 30.0f;
        fillCircle(a.WorldPosition - camera.getPosition(), 2, Color::yellow);
    }

    if (debug) {
        char totalTiles[200];
        sprintf(totalTiles, "Tiles rendered: %i", tileCount);
        drawText(10,30,totalTiles,255,255,255,255);
    }
    
}