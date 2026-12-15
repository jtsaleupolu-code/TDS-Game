#ifndef PLAYER_H_
#define PLAYER_H_

#include <engine.h>
#include <transform.h>
#include <collision.h>
#include <Camera.h>
#include <BaseLevel.h>
#include <Weapon.h>
#include <vector>
#include <memory>

#include <Character.h>


/*class Player {
    private:
        Transform transform;
        Vec2 WorldPosition;
        Vec2 velocity;
        float speed = 100;

        float targetAngle;
        Texture tex;

        Rect playerBounds;

        std::unique_ptr<Weapon> weapon;

    public:
        Player(Transform transform, Texture texture) : transform(transform), tex(texture) {};
        Player() {};
        ~Player() {};

        // getters
        Transform getTrans() {return transform;}
        Texture getTex() {return tex;}
        Vec2 getVel() {return velocity;}
        float gettargetAngle() {return targetAngle;}

        Rect getPlayerBounds() {return playerBounds;}

        Vec2 getWorldPos() {return WorldPosition;}
        float getSpeed() {return speed;}

        Weapon* getWeapon() {return weapon.get();}

        // setters
        void setTrans(Transform transform);
        void setTrans(float angle);
        void setTex(Texture texture);
        void setVel(Vec2 velocity);
        void setTargetAngle(float targetAngle);

        void setWeapon(std::unique_ptr<Weapon> newWeapon);

        void updatePlayerBounds(Rect newBounds);

        void setSpeed(float s);

        void setWorldPos(Vec2 pos);
        // functions
        void renderPlayer(Camera cam, bool debug);
        void playerController(Camera &camera, BaseLevel &level, float dt);


};*/

class Player : public Character {
    private:
        Vec2 velocity;
        float speed = 100;


        std::unique_ptr<Weapon> weapon;

    public:
        //Player(Transform transform, Texture texture) : transform(transform), tex(texture) {};
        Player(Transform transform, Vec2 WorldPosition, float TargetAngle, Texture sprite, Rect bounds) : 
        Character(transform, WorldPosition, TargetAngle, sprite, bounds) {};
        Player() : Character() {};
        ~Player() {};

        // getters
        Vec2 getVel() {return velocity;}
        float getSpeed() {return speed;}
        Weapon* getWeapon() {return weapon.get();}

        // setters
        void setVel(Vec2 velocity);
        void setSpeed(float s);
        void setWeapon(std::unique_ptr<Weapon> newWeapon);

        //void updatePlayerBounds(Rect newBounds);
        //void renderPlayer(Camera cam, bool debug);
        //void playerController(Camera &camera, BaseLevel &level, float dt);

        // functions
        void updateBounds(Rect rect) override;
        void render(Camera camera, bool debug) override;
        void CharacterController(Camera &camera, BaseLevel &level, float dt) override;

};

#endif