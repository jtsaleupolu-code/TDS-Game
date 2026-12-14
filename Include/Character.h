#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <engine.h>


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
        
};

#endif