#include <raylib.h>

constexpr int tileSize = 32;
constexpr int gridHeight = 17;
constexpr int gridWidth = 17;
constexpr int fontSize = 32;


int main(){

    InitWindow(gridWidth * tileSize, gridHeight * tileSize, "pirouette");
    SetTargetFPS(60);

    while (!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(BLACK);
        const int centeredTextOffset = (MeasureText("@", fontSize) - tileSize)/2;
        DrawText("@", tileSize * (gridWidth/2) + centeredTextOffset, tileSize * (gridHeight/2) + centeredTextOffset, fontSize, GREEN);
        EndDrawing();

    }

    CloseWindow();

    return 0;
}