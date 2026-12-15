#include <Player.h>
#include <iostream>
//Player::Player() {};

//void Player::setTrans(Transform transform) {this->transform = transform;}
//void Player::setTrans(float angle) {this->transform.localAngle = angle;}
//void Player::setTex(Texture texture) {this->tex = texture;}
//void Player::setVel(Vec2 velocity) {this->velocity = velocity;}
//void Player::setTargetAngle(float targetAngle) {this->targetAngle = targetAngle;}
void Player::setSpeed(float s) {this->speed = s;}

void Player::setWeapon(std::unique_ptr<Weapon> newWeapon) {weapon = std::move(newWeapon);}

//void Player::updatePlayerBounds(Rect newBounds) {this->playerBounds = newBounds;}

//void Player::setWorldPos(Vec2 pos) {this->WorldPosition = pos;}


/*void Player::renderPlayer(Camera cam, bool debug) {
    Vec2 ScreenPos;
    ScreenPos.x = WorldPosition.x - cam.getPosition().x;
    ScreenPos.y = (WorldPosition.y - cam.getPosition().y);
    //drawTexture(tex, getTrans().localPosition - getTrans().localScale/2, getTrans().localScale, getTrans().localAngle);
    drawTexture(tex, ScreenPos, getTrans().localScale, getTrans().localAngle);

    if (debug) {
        drawRect(playerBounds.x - cam.getPosition().x, playerBounds.y - cam.getPosition().y, playerBounds.width, playerBounds.height, Color::red, 0.0f);
    }
    
}*/

/*void Player::playerController(Camera &camera, BaseLevel &level, float dt) {


    // Mouse aiming -------------------------------
    Vec2 mxy = mousePosition();

    mxy.x *= scaleX;
    mxy.y *= scaleY;

    mxy.x += camera.getPosition().x;
    mxy.y += camera.getPosition().y;

    Vec2 forward = mxy - WorldPosition;
    float targetAngle = atan2(forward.y, forward.x) / M_PI * 180.0f; 

    setTrans(targetAngle);

    // Movement  ----------------------------
    Vec2 movement;

    if(keyIsPressed(KEY_W)) {movement.y += Vec2::up.y;}
    if(keyIsPressed(KEY_S)) {movement.y += Vec2::down.y;}
    if(keyIsPressed(KEY_A)) {movement.x += Vec2::left.x;}
    if(keyIsPressed(KEY_D)) {movement.x += Vec2::right.x;}
    //if(keyIsPressed(KEY_LSHIFT)) {setSpeed(140);} else {setSpeed(100);}

    movement = Normalize(movement);

    // Attacking -------------------------------
    forward = Normalize(forward);
    Vec2 playerCentre = {WorldPosition.x + getTrans().localScale.x * 0.5f, WorldPosition.y + getTrans().localScale.y * 0.5f};
    getWeapon()->Update(dt);
    if(mouseButtonIsPressed(MOUSE_BUTTON_LEFT)) {weapon->Attack(playerCentre, forward, level);}

    // collision checks

    // wall collisions -----------------------------

    Vec2 newPos;

    newPos = WorldPosition;
    newPos.x += movement.x * getSpeed() * dt;
    Rect newRect = getPlayerBounds();
    newRect.x = newPos.x + 15;
    if (!level.IsBlockedRect(newRect)) {WorldPosition.x = newPos.x;}

    newPos.y += movement.y * getSpeed() * dt;
    newRect = getPlayerBounds();
    newRect.y = newPos.y + 5;
    if (!level.IsBlockedRect(newRect)) {WorldPosition.y = newPos.y;}

    updatePlayerBounds(Rect{WorldPosition.x + 15, WorldPosition.y + 5, 30, 30});

    // Working on collision checks
}*/

void Player::updateBounds(Rect rect) {this->bounds = rect;}

void Player::PlayerController(Camera &camera, BaseLevel &level, float dt) {
    // Mouse aiming -------------------------------
    Vec2 mxy = mousePosition();

    mxy.x *= scaleX;
    mxy.y *= scaleY;

    mxy.x += camera.getPosition().x;
    mxy.y += camera.getPosition().y;

    Vec2 forward = mxy - WorldPosition;
    float targetAngle = atan2(forward.y, forward.x) / M_PI * 180.0f; 

    //setTrans(targetAngle);
    transform.localAngle = targetAngle;

    // Movement  ----------------------------
    Vec2 movement;

    if(keyIsPressed(KEY_W)) {movement.y += Vec2::up.y;}
    if(keyIsPressed(KEY_S)) {movement.y += Vec2::down.y;}
    if(keyIsPressed(KEY_A)) {movement.x += Vec2::left.x;}
    if(keyIsPressed(KEY_D)) {movement.x += Vec2::right.x;}
    //if(keyIsPressed(KEY_LSHIFT)) {setSpeed(140);} else {setSpeed(100);}

    movement = Normalize(movement);

    // Attacking -------------------------------
    forward = Normalize(forward);
    Vec2 playerCentre = {WorldPosition.x + transform.localScale.x * 0.5f, WorldPosition.y + transform.localScale.y * 0.5f};
    getWeapon()->Update(dt);
    if(mouseButtonIsPressed(MOUSE_BUTTON_LEFT)) {weapon->Attack(playerCentre, forward, level);}

    // collision checks

    // wall collisions -----------------------------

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

/*void Player::render(Camera camera, bool debug) {
    Vec2 ScreenPos;
    ScreenPos.x = WorldPosition.x - camera.getPosition().x;
    ScreenPos.y = (WorldPosition.y - camera.getPosition().y);
    //drawTexture(tex, getTrans().localPosition - getTrans().localScale/2, getTrans().localScale, getTrans().localAngle);
    drawTexture(sprite, ScreenPos, transform.localScale, transform.localAngle);

    if (debug) {
        drawRect(bounds.x - camera.getPosition().x, bounds.y - camera.getPosition().y, bounds.width, bounds.height, Color::red, 0.0f);
    }
}*/
