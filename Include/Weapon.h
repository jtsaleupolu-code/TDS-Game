#ifndef WEAPON_H_
#define WEAPON_H_

#include <engine.h>
#include <BaseLevel.h>


class Weapon {

    protected:
        int damage;
        float cooldown;
        float attackSpeed;
    public:
        Weapon(int damage, float cooldown, float attackSpeed) : 
        damage(damage), cooldown(cooldown), attackSpeed(attackSpeed) {};

        virtual ~Weapon() = default;


        virtual void Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) = 0;

        void Update(float dt);
};

class RangedWeapon : public Weapon {
    protected:
        float projectileSpeed;
        //float fireRate;
        int magSize;
        float spread = 0.0f;
    public:
        RangedWeapon(int damage, float cooldown, float attackSpeed, float projectileSpeed, int magSize, float spread) : 
        Weapon(damage, cooldown, attackSpeed), projectileSpeed(projectileSpeed), magSize(magSize), spread(spread) {};

        ~RangedWeapon() {};

        void Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) override;
};

class AssaultRifle : public RangedWeapon {

    public:
        AssaultRifle();
        AssaultRifle(int damage, float cooldown, float attackSpeed, float projectileSpeed, int magSize, float spread) : 
        RangedWeapon(damage, cooldown, attackSpeed, attackSpeed, magSize, spread) {};

        ~AssaultRifle() {};

        void Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level);
};



#endif