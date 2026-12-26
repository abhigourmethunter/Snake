#include <stdlib.h>
#include <time.h>
#include <raylib.h>
#include "game/game.h"
#include "grid/grid.h"

#define WINDOW_SIZE 1000


int main(){

    srand((unsigned int)time(NULL));

    SetTargetFPS(60);

    initializeGrid(WINDOW_SIZE);

    Game game;
    initializeGame(&game);

    InitWindow(WINDOW_SIZE, WINDOW_SIZE, "Snake");
    
    while (!WindowShouldClose())
    {
        updateGame(&game);

        BeginDrawing();
            ClearBackground(BLACK);
            drawGame(&game);
        EndDrawing();
    }

    CloseWindow();
    
    return 0;
}