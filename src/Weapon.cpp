#include <Weapon.h>
#include <iostream>

void Weapon::Update(float dt) {
    if (cooldown > 0.0f) {cooldown -= dt;}
}

void RangedWeapon::Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) {
    //printf("Ranged weapon attack\n");
    // 1) spawn projectile if none
    if (cooldown > 0.0f) {return;}
    level.projectileManager.AddProjectile(worldPosition, forward, this->projectileSpeed);
    cooldown = 1.0f / attackSpeed;


}

void AssaultRifle::Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) {
    this->RangedWeapon::Attack(worldPosition, forward, level);
}

AssaultRifle::AssaultRifle() : RangedWeapon(10, 1.0f, 10.0f, 1000.0f, 20, 0.0f) {}