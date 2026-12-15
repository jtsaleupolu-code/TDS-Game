#include <Enemy.h>

void Enemy::updateBounds(Rect rect) {this->bounds = rect;}

/*void Enemy::render(Camera camera, bool debug) {
    Vec2 ScreenPos;
    ScreenPos.x = WorldPosition.x - camera.getPosition().x;
    ScreenPos.y = (WorldPosition.y - camera.getPosition().y);
    //drawTexture(tex, getTrans().localPosition - getTrans().localScale/2, getTrans().localScale, getTrans().localAngle);
    drawTexture(sprite, ScreenPos, transform.localScale, transform.localAngle);

    if (debug) {
        drawRect(bounds.x - camera.getPosition().x, bounds.y - camera.getPosition().y, bounds.width, bounds.height, Color::red, 0.0f);
    }
}*/

void Enemy::EnemyController(Camera &camera, Player &player, BaseLevel &level, float dt) {

    // needing a finite state machine

    // face towards player
    Vec2 playerpos = player.getWorldPosition();
    Vec2 forward = playerpos - WorldPosition;
    float targetAngle = atan2(forward.y, forward.x) / M_PI * 180.0f; 
    transform.localAngle = targetAngle;

    // set movement direction towards player
    forward = Normalize(forward);
    Vec2 movement(forward.x * getSpeed(), forward.y * getSpeed());


    // check for wall collisions and update movement
    Vec2 newPos;

    newPos = WorldPosition;
    newPos.x += movement.x * getSpeed() * dt;
    Rect newRect = bounds;
    newRect.x = newPos.x + 15;
    if (!level.IsBlockedRect(newRect)) {WorldPosition.x = newPos.x;}

    newPos.y += movement.y * getSpeed() * dt;
    newRect = bounds;
    newRect.y = newPos.y + 5;
    if (!level.IsBlockedRect(newRect)) {WorldPosition.y = newPos.y;}

    updateBounds(Rect{WorldPosition.x + 15, WorldPosition.y + 5, 30, 30});

}