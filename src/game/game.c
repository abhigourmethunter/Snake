#include "game.h"
#include "../grid/grid.h"
#include <stdlib.h>


void initializeGame(Game *game){
    initializeSnake(&game->snake);
    initializeFood(&game->food, GRID_SIZE);
    game->score = 0;

    // hardcoded this for now, not sure how exactly the setup for adding walls will be yet
    // game->numWalls = 0;
    // game->walls = (Wall*)malloc(sizeof(Wall) * game->numWalls);
}

void updateGame(Game *game){
    updateSnake(&game->snake);
}

void drawGame(Game *game){
    drawSnake(&game->snake);
    
    // for(int i=0; i < game->numWalls; ++i ){
    //     drawWall(&game->walls[i]);
    // }

    drawFood(&game->food);
}