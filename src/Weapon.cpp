#include <Weapon.h>
#include <iostream>


void RangedWeapon::Attack(Vec2 &worldPosition, float rotation, BaseLevel &level) {
    //printf("Ranged weapon attack\n");
    // 1) spawn projectile if none
    level.projectileManager.AddProjectile(worldPosition, rotation, this->projectileSpeed);


}

void AssaultRifle::Attack(Vec2 &worldPosition, float rotation, BaseLevel &level) {
    this->RangedWeapon::Attack(worldPosition, rotation, level);
}

AssaultRifle::AssaultRifle() : RangedWeapon(10, 2.0f, 100.0f, 3.0f, 20, 0.0f) {}