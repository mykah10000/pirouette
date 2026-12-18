#pragma once

#include "entity.h"

struct Player : Character{
    void moveForward(const Map& m);
    void moveBackward(const Map& m);
    void moveLeft(const Map& m);
    void moveRight(const Map& m);
    void attack();
};