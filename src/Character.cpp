#include <Character.h>

void Character::setTransform(Transform t) {transform = t;}
void Character::setWorldPosition(Vec2 w) {WorldPosition = w;}
void Character::setTargetAngle(float t) {TargetAngle = t;}
void Character::setSprite(Texture s) {sprite = s;}
void Character::setBounds(Rect b) {bounds = b;}

void Character::render(Camera camera, bool debug) {
    Vec2 ScreenPos;
    ScreenPos.x = WorldPosition.x - camera.getPosition().x;
    ScreenPos.y = (WorldPosition.y - camera.getPosition().y);
    //drawTexture(tex, getTrans().localPosition - getTrans().localScale/2, getTrans().localScale, getTrans().localAngle);
    drawTexture(sprite, ScreenPos, transform.localScale, transform.localAngle);

    if (debug) {
        drawRect(bounds.x - camera.getPosition().x, bounds.y - camera.getPosition().y, bounds.width, bounds.height, Color::red, 0.0f);
    }
}