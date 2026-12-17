#include "config.h"
#include "entity.h"
#include "map.h"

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

    //entities

    map level{4000,4000};
    Character player{0, 0, '@', GREEN};
    Entity camera{0, 0 / 2};
    Character tower{2000, 2000, 'I', BLUE};

    SetTargetFPS(240);

    double accumulator = 0.0;
    double previousTime = GetTime();

    //measurements only
    int ticksThisSecond = 0;
    int measuredTps = 0;
    double secondStart = previousTime;
    bool moving = false;
    int ticksTillMove = 0;

    while (!WindowShouldClose()){


        //tick system (128 ticks per second)
        const double now = GetTime();
        accumulator += now - previousTime;
        previousTime = now;

        int ticks = 0;

        //tick loop (everything tick based runs here)
        while(accumulator >= tickLength && ticks < maxTicksPerFrame){

            //movement
        if(moving){
            --ticksTillMove;
            if(ticksTillMove == 0){
                moving = false;
            }
        } else {
            float dx = 0, dy = 0;
            if(IsKeyPressed(KEY_W) || IsKeyDown(KEY_W)){
                moving = true;
                ticksTillMove = 16;
                dy -= 1*((fontSize*8)/(ticksPerSecond/16));
            }
            if(IsKeyPressed(KEY_A) || IsKeyDown(KEY_A)){
                moving = true;
                ticksTillMove = 16;
                dx -= 1*((fontSize*8)/(ticksPerSecond/16));
            }
            if(IsKeyPressed(KEY_D) || IsKeyDown(KEY_D)){
                moving = true;
                ticksTillMove = 16;
                dx += 1*((fontSize*8)/(ticksPerSecond/16));
            }
            if(IsKeyPressed(KEY_S) || IsKeyDown(KEY_S)){
                moving = true;
                ticksTillMove = 16;
                dy += 1*((fontSize*8)/(ticksPerSecond/16));
            }
            if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) || IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                moving = true;
                ticksTillMove = 32;
                player.attack(player, camera);
            }
            if(ticksTillMove > 0){
                tryMove(camera,dx,dy, level);
                tryMove(player, dx, dy, level);
            }
        }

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
        drawEntity(player,camera);
        drawEntity(tower, camera);
        DrawFPS(10,10);
        DrawText(TextFormat("TPS: %d", measuredTps),10,30,20, LIME);
        DrawText(TextFormat("Camera X: %.1f", camera.x),10,50,20, LIME);
        DrawText(TextFormat("Camera Y: %.1f", camera.y),10,70,20, LIME);
        if(IsKeyPressed(KEY_ESCAPE) || IsKeyDown(KEY_ESCAPE)){
            CloseWindow();
        }
        EndDrawing();

    }

    CloseWindow();

    return 0;
}