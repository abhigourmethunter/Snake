#ifndef GAME
#define GAME

#include "../snake/snake.h"
#include "../food/food.h"
// #include "../wall/wall.h"
#include "../settings/settings.h"


typedef struct game{
    Snake snake;
    Food food;
    int score;

    // int numWalls;
    // Wall *walls;

    Settings settings;
} Game;


void initializeGame(Game *game);
void updateGame(Game *game);
void drawGame(Game *game);

#endif