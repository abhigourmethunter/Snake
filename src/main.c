#include <stdlib.h>
#include <time.h>
#include <raylib.h>
#include "game/game.h"

#define WINDOW_SIZE 900


int main(){

    srand((unsigned int)time(NULL));

    SetTargetFPS(60);

    Game game;
    initializeGame(&game, WINDOW_SIZE);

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