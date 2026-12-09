#ifndef WEAPON_H_
#define WEAPON_H_



class Projectile {

};

class Weapon {

    protected:
        int damage;
        float cooldown;
    public:
        Weapon(int damage, float cooldown) : 
        damage(damage), cooldown(cooldown) {};

        virtual ~Weapon() = default;


        virtual void Attack() = 0;
};

class RangedWeapon : public Weapon {
    protected:
        float projectileSpeed;
        float fireRate;
        int magSize;
        float spread = 0.0f;
    public:
        RangedWeapon(int damage, float cooldown, float projectileSpeed, float fireRate, int magSize, float spread) : 
        Weapon(damage, cooldown), projectileSpeed(projectileSpeed), fireRate(fireRate), magSize(magSize), spread(spread) {};

        ~RangedWeapon() {};

        void Attack() override;
};

class AssaultRifle : public RangedWeapon {

    public:
        AssaultRifle();
        AssaultRifle(int damage, float cooldown, float projectileSpeed, float fireRate, int magSize, float spread) : 
        RangedWeapon(damage, cooldown, projectileSpeed, fireRate, magSize, spread) {};

        ~AssaultRifle() {};
};



#endif