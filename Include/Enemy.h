#ifndef ENEMY_H_
#define ENEMY_H_

#include <Character.h>
#include <engine.h>
#include <Player.h>

class Enemy : public Character {
    private:
        float speed = 5;

    public:
        Enemy(Transform transform, Vec2 WorldPosition, float TargetAngle, Texture sprite, Rect bounds) : 
        Character(transform, WorldPosition, TargetAngle, sprite, bounds) {};
        
        Enemy() : Character() {};
        ~Enemy() {};

        float getSpeed() {return speed;}

        void setSpeed(float s);


        // THESE TO BE PUT IN ENEMY CONTROLLER: THESE ARE BASE STATES.
        // states for a state machine
        // follow state
        // path find state
        // maybe, listening state



        void updateBounds(Rect rect) override;
        //void render(Camera camera, bool debug) override;
        void EnemyController(Camera &camera, Player &player, BaseLevel &level, float dt);
};


#endif