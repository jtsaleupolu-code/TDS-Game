#ifndef BASELEVEL_H_
#define BASELEVEL_H_

#include <TileMap.h>
#include <Camera.h>
#include <engine.h>
#include <vector>

/*
So far level is just a tile map but
we can probably add other info like spawn points,
enemy spawns and some other data
*/

struct Projectile {
    float speed;
    float rotation;
    Vec2 WorldPosition;
};

class ProjectileManager {
    public:
        std::vector<Projectile> projectiles;

        void AddProjectile(Vec2 &worldPosition, float rotation, float projectileSpeed);
};

class BaseLevel {

    public:
        TileMap tilemap;

        ProjectileManager projectileManager;

        bool IsBlocked(Vec2 pos);
        bool IsBlockedRect(Rect playerBounds);

        void Load(const std::string &filename);
        void Update(float dt);
        void Render(Camera& camera);
};

#endif