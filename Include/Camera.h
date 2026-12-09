#ifndef CAMERA_H_
#define CAMERA_H_

#include <engine.h>
#include <iostream>

class Camera {

    private:
        Vec2 Position = Vec2(0,0);

    public:
        Vec2 getPosition() {return Position;}
        void setPosition(Vec2 pos) {this->Position = pos;}

        void Follow(Vec2 targetPos, float dt) {
            float targetCamX = targetPos.x - (LOGICAL_W * 0.5f);
            float targetCamY = targetPos.y - (LOGICAL_H * 0.5f);

            Position.x += (targetCamX - Position.x) * 2 * dt;
            Position.y += (targetCamY - Position.y) * 2 * dt;


            if(std::abs(targetCamX - Position.x) < 0.5f) {Position.x = targetCamX;}
            if(std::abs(targetCamY - Position.y) < 0.5f) {Position.y = targetCamY;}
            //Position.x = targetCamX;
            //Position.y = targetCamY;

        }
};



#endif