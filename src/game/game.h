#ifndef GAME
#define GAME

#include "../snake/snake.h"
#include "../food/food.h"
// #include "../wall/wall.h"
#include "../settings/settings.h"

#define GRID_SIZE 45

extern int DIM_MULTIPLIER;

typedef struct game{
    Snake snake;
    Food food;
    int score;

    // int numWalls;
    // Wall *walls;

    Settings settings;
} Game;


void initializeGame(Game *game, int windowSize);
void updateGame(Game *game);
void drawGame(Game *game);

#endif