#pragma once

#include <raylib.h>
#include <vector>
#include "map.h"

struct EntityBuckets{
    
};

struct Entity {
    float x;
    float y;
};

struct Character : Entity{
    char glyph;
    Color color;

    void attack(Character c, Entity camera);
};

struct Object : Entity{

};

void drawText(const Character& c);

void tryMove(Entity& e, float dx, float dy, Map m);

void drawEntity(Character& c, Entity camera);

Vector2 getRelativePosition(Entity e, Entity r);