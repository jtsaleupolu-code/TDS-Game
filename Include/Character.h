#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <engine.h>
#include <transform.h>
#include <Camera.h>
#include <BaseLevel.h>


class Character {
    protected:
        Transform transform;
        Vec2 WorldPosition;
        float TargetAngle;
        Texture sprite;
        Rect bounds;
    public:
        Character(Transform transform, Vec2 WorldPosition, float TargetAngle, Texture sprite, Rect bounds) :
        transform(transform), WorldPosition(WorldPosition), TargetAngle(TargetAngle), sprite(sprite), bounds(bounds) {};

        Character() {};

        virtual ~Character() = default;

        // getters
        Transform getTransform() {return transform;}
        Vec2 getWorldPosition() {return WorldPosition;}
        float getTargetAngle() {return TargetAngle;}
        Texture getSprite() {return sprite;}
        Rect getBounds() {return bounds;}
        
        // setters
        void setTransform(Transform t);
        void setWorldPosition(Vec2 w);
        void setTargetAngle(float t);
        void setSprite(Texture s);
        void setBounds(Rect b);

        void render(Camera camera, bool debug);
        
        virtual void updateBounds(Rect rect) = 0;
        //virtual void render(Camera camera, bool debug) = 0;
        //virtual void CharacterController(Camera &camera, BaseLevel &level, float dt) = 0;
};

#endif