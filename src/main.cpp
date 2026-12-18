#include "config.h"
#include "entity.h"
#include "map.h"
#include "player.h"
#include <raylib.h>
#include <list>
#include <algorithm>
#include <unordered_set>
#include <iostream>

std::unordered_set<int> pressedKeysSet;


void enterBorderless(){
    const int monitor = GetCurrentMonitor();
    const Vector2 pos = GetMonitorPosition(monitor);

    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetWindowPosition(static_cast<int>(pos.x), static_cast<int>(pos.y));
    SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor) + 1);

}

int main(){

    InitWindow(1280, 720, "pirouette");
    if(!windowed) enterBorderless();
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    

    //entities

    Map level{4000,4000};

    int horizontalBuckets = static_cast<int>(level.horizontal)/screenWidth + 1;
    int verticalBuckets = static_cast<int>(level.vertical)/screenHeight + 1;

    std::vector<std::vector<std::vector<Character>>> entityBuckets(verticalBuckets, std::vector<std::vector<Character>>(horizontalBuckets));
    Player player{0,0, '@', GREEN};
    Entity camera{0, 0};
    Character tower1{1000, 1000, 'I', BLUE};
    Character tower2{2000, 1000, 'I', BLUE};
    Character tower3{3000, 1000, 'I', BLUE};
    Character tower4{1000, 2000, 'I', BLUE};
    Character tower5{1000, 3000, 'I', BLUE};
    Character tower6{2000, 2000, 'I', BLUE};

    entityBuckets[static_cast<int>(tower1.y) / screenHeight][static_cast<int>(tower1.x) / screenWidth].push_back(tower1);
    entityBuckets[static_cast<int>(tower2.y) / screenHeight][static_cast<int>(tower2.x) / screenWidth].push_back(tower2);
    entityBuckets[static_cast<int>(tower3.y) / screenHeight][static_cast<int>(tower3.x) / screenWidth].push_back(tower3);
    entityBuckets[static_cast<int>(tower4.y) / screenHeight][static_cast<int>(tower4.x) / screenWidth].push_back(tower4);
    entityBuckets[static_cast<int>(tower5.y) / screenHeight][static_cast<int>(tower5.x) / screenWidth].push_back(tower5);
    entityBuckets[static_cast<int>(tower6.y) / screenHeight][static_cast<int>(tower6.x) / screenWidth].push_back(tower6);
    
    for(auto x : entityBuckets){
        for(auto y : x){
            std::cout << y.size() << " ";
        }
        std::cout << "\n";
    }
    
    
    SetTargetFPS(240);

    double accumulator = 0.0;
    double previousTime = GetTime();

    //measurements only
    int ticksThisSecond = 0;
    int measuredTps = 0;
    double secondStart = previousTime;

    while (!WindowShouldClose()){

        //movement 
        int keyPressed;
        while ((keyPressed = GetKeyPressed()) != 0){
            if(auto keyValue = actions.find(keyPressed); keyValue != actions.end() && pressedKeysSet.find(keyPressed) == pressedKeysSet.end()){
                pressedKeysSet.insert(keyPressed);
            }
        }

        //tick system (128 ticks per second)
        const double now = GetTime();
        accumulator += now - previousTime;
        previousTime = now;

        int ticks = 0;

        //tick loop (everything tick based runs here)
        while(accumulator >= tickLength && ticks < maxTicksPerFrame){

            //movement
            for(auto i = pressedKeysSet.begin(); i != pressedKeysSet.end();){
                if(IsKeyDown(*i)){
                    actions.at(*i)(player,level);
                    ++i;
                } else {
                    i = pressedKeysSet.erase(i);
                }
            }
            // if(IsKeyPressed(KEY_W) || IsKeyDown(KEY_W)){
            //     moving = true;
            //     ticksTillMove = 16;
            //     dy -= 1*((fontSize*8)/(ticksPerSecond/16));
            // }
            // if(IsKeyPressed(KEY_A) || IsKeyDown(KEY_A)){
            //     moving = true;
            //     ticksTillMove = 16;
            //     dx -= 1*((fontSize*8)/(ticksPerSecond/16));
            // }
            // if(IsKeyPressed(KEY_D) || IsKeyDown(KEY_D)){
            //     moving = true;
            //     ticksTillMove = 16;
            //     dx += 1*((fontSize*8)/(ticksPerSecond/16));
            // }
            // if(IsKeyPressed(KEY_S) || IsKeyDown(KEY_S)){
            //     moving = true;
            //     ticksTillMove = 16;
            //     dy += 1*((fontSize*8)/(ticksPerSecond/16));
            // }
            // if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            //     moving = true;
            //     ticksTillMove = 32;
            //     player.attack(player, camera);
            // }
            // if(ticksTillMove > 0){
            //     tryMove(camera,dx,dy, level);
            //     tryMove(player, dx, dy, level);
            // }

            //tick calculation
            accumulator -= tickLength;
            ++ticks;
            ++ticksThisSecond;
        }


        if(ticks == maxTicksPerFrame) accumulator = 0.0;

        if(now - secondStart >= 1.0){
            measuredTps = ticksThisSecond;
            ticksThisSecond = 0;
            secondStart += 1.0;
        }

        //game loop (logic)
        BeginDrawing();
        ClearBackground(BLACK);
        camera.x = player.x;
        camera.y = player.y;
        drawEntity(player,camera);
        int entitiesDrawn = 0;
        Vector2 playerBuckets = {player.x/screenWidth, player.y/screenHeight};
        for(int i = playerBuckets.x -1; i<=playerBuckets.x+1;i++){
            for(int k = playerBuckets.y-1;k<=playerBuckets.y+1;k++){
                if((i >= 0 && i < horizontalBuckets) && (k >= 0 && k <verticalBuckets)){
                    for(auto entities : entityBuckets[k][i]){
                        drawEntity(entities, camera);
                        entitiesDrawn++;
                    }
                }
            }
        }
        DrawFPS(10,10);
        DrawText(TextFormat("TPS: %d", measuredTps),10,30,20, LIME);
        DrawText(TextFormat("Camera X: %.1f", camera.x),10,50,20, LIME);
        DrawText(TextFormat("Camera Y: %.1f", camera.y),10,70,20, LIME);
        DrawText(TextFormat("Entities drawn: %d", entitiesDrawn),10,90,20, LIME);
        if(IsKeyPressed(KEY_ESCAPE) || IsKeyDown(KEY_ESCAPE)){
            CloseWindow();
        }
        EndDrawing();

    }

    CloseWindow();

    return 0;
}