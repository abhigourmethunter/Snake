#include "game.h"
#include <stdlib.h>


int DIM_MULTIPLIER;

void initializeGame(Game *game, int windowSize){
    initializeSnake(&game->snake);
    initializeFood(&game->food, GRID_SIZE);
    game->score = 0;

    // hardcoded this for now, not sure how exactly the setup for adding walls will be yet
    // game->numWalls = 0;
    // game->walls = (Wall*)malloc(sizeof(Wall) * game->numWalls);

    DIM_MULTIPLIER = windowSize / GRID_SIZE;
}

void updateGame(Game *game){

}

void drawGame(Game *game){
    drawSnake(&game->snake, DIM_MULTIPLIER);
    
    // for(int i=0; i < game->numWalls; ++i ){
    //     drawWall(&game->walls[i], DIM_MULTIPLIER);
    // }

    drawFood(&game->food, DIM_MULTIPLIER);
}