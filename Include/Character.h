#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <engine.h>
#include <Camera.h>
#include <BaseLevel.h>


class Character {
    protected:
        Transform transform;
        Vec2 WorldPosition;
        float TargetAngle
        Texture sprite;
        Rect bounds;
    public:
        Character(Transform transform, Vec2 WorldPosition, float TargetAngle, Texture sprite, Rect bounds) :
        transform(transform), WorldPosition(WorldPosition), TargetAngle(TargetAngle), sprite(sprite), bounds(bounds) {};

        virtual ~Character() = default;
        
        virtual void updateBounds(Rect rect) = 0;
        virtual void render(Camera camera) = 0;
        virtual void CharacterController(Camera &camera, BaseLevel &level, float dt) = 0;
};

#endif