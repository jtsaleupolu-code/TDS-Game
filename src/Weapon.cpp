#include <Weapon.h>
#include <iostream>


void RangedWeapon::Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) {
    //printf("Ranged weapon attack\n");
    // 1) spawn projectile if none
    level.projectileManager.AddProjectile(worldPosition, forward, this->projectileSpeed);


}

void AssaultRifle::Attack(Vec2 &worldPosition, Vec2 &forward, BaseLevel &level) {
    this->RangedWeapon::Attack(worldPosition, forward, level);
}

AssaultRifle::AssaultRifle() : RangedWeapon(10, 2.0f, 100.0f, 3.0f, 20, 0.0f) {}