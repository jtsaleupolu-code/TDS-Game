#include <Player.h>
#include <iostream>
//Player::Player() {};

void Player::setTrans(Transform transform) {this->transform = transform;}
void Player::setTrans(float angle) {this->transform.localAngle = angle;}
void Player::setTex(Texture texture) {this->tex = texture;}
void Player::setVel(Vec2 velocity) {this->velocity = velocity;}
void Player::setTargetAngle(float targetAngle) {this->targetAngle = targetAngle;}
void Player::setSpeed(float s) {this->speed = s;}

void Player::updatePlayerBounds(Rect newBounds) {this->playerBounds = newBounds;}

void Player::setWorldPos(Vec2 pos) {this->WorldPosition = pos;}


void Player::renderPlayer(Camera cam) {
    Vec2 ScreenPos;
    ScreenPos.x = WorldPosition.x - cam.getPosition().x;
    ScreenPos.y = (WorldPosition.y - cam.getPosition().y);
    //drawTexture(tex, getTrans().localPosition - getTrans().localScale/2, getTrans().localScale, getTrans().localAngle);
    drawTexture(tex, ScreenPos, getTrans().localScale, getTrans().localAngle);

    drawRect(ScreenPos.x, ScreenPos.y, playerBounds.width, playerBounds.height, Color::red, 0.0f);
}

void Player::playerController(BaseLevel &level, float dt) {


    // Mouse aiming
    Vec2 mxy = mousePosition();

    mxy.x *= scaleX;  //scaleX
    mxy.y *= scaleY;  //scaleY
    //printf("WorldPos of player: %d\n", WorldPosition);
    Vec2 forward = mxy - getTrans().localPosition; // WorldPosition;//
    float targetAngle = atan2(forward.y, forward.x) / M_PI * 180.0f; 

    setTrans(targetAngle);

    // Movement 
    Vec2 movement;

    if(keyIsPressed(KEY_W)) {movement.y += Vec2::up.y;}
    if(keyIsPressed(KEY_S)) {movement.y += Vec2::down.y;}
    if(keyIsPressed(KEY_A)) {movement.x += Vec2::left.x;}
    if(keyIsPressed(KEY_D)) {movement.x += Vec2::right.x;}
    //if(keyIsPressed(KEY_LSHIFT)) {setSpeed(140);} else {setSpeed(100);}

    movement = Normalize(movement);

    // collision check here

    Vec2 newPos = Vec2(
        WorldPosition.y + movement.y * getSpeed() * dt, 
        WorldPosition.x + movement.x * getSpeed() * dt);

    // need to update a rect around player -- potentially boundingbox
    updatePlayerBounds(Rect{newPos.x, newPos.y, 30, 30});

    // wanting to do collision check between playerBounds and overlapping tiles
    // switching to fixed collision box that can be used for enemies

    if (level.IsBlocked(newPos)) {
        printf("In a solid Block\n");
        //WorldPosition.y = newPos.y;
        //WorldPosition.x = newPos.x;

    }

    WorldPosition.y += movement.y * getSpeed() * dt;
    WorldPosition.x += movement.x * getSpeed() * dt;

    // Working on collision checks
    
    
}
