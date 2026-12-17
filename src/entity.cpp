#include <raylib.h>
#include <algorithm>
#include "config.h"
#include "entity.h"
#include "map.h"

void drawText(const Character& c){
    const char text[2] = {c.glyph, '\0'};
    DrawText(text, c.x, c.y, fontSize, c.color); 
}

void drawEntity(Character& c, Entity camera){
    const char text[2] = {c.glyph, '\0'};
    Vector2 relativePosition = getRelativePosition(c, camera);
    DrawText(text, relativePosition.x + GetScreenWidth()/2, relativePosition.y  + GetScreenHeight()/2, fontSize, c.color);
}

void tryMove(Entity& e, float dx, float dy, map m){
    e.x = std::clamp(e.x + dx, 0.f, m.horizontal-1);
    e.y = std::clamp(e.y + dy, 0.f, m.vertical-1);
}

void Character::attack(Character c, Entity camera){
    const char text[2] = {'*', '\0'};
    Vector2 relativePosition = getRelativePosition(c, camera);
    for(int i = 0; i<3;i++){
        for(int k = 0; k<3;k++){
           DrawText(text, relativePosition.x + (GetScreenWidth()/2) + (i*fontSize) - fontSize, relativePosition.y + (GetScreenHeight()/2) + (k*fontSize) - fontSize, fontSize*2, RED);
        }
    }
}

Vector2 getRelativePosition(Entity e, Entity r){
    Vector2 result = {e.x - r.x, e.y - r.y};
    return result;
}