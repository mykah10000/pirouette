#include "entity.h"
#include "player.h"

constexpr float moveStep = 2.f;

void Player::moveForward(const Map& m){
    tryMove(*this, 0.f, -moveStep, m);
}

void Player::moveBackward(const Map& m){
    tryMove(*this, 0.f, moveStep, m);
}

void Player::moveLeft(const Map& m){
    tryMove(*this,-moveStep, 0.f , m);
}

void Player::moveRight(const Map& m){
    tryMove(*this,moveStep, 0.f,  m);
}
