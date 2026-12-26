#include "food.h"
#include "../grid/grid.h"
#include <stdlib.h>
#include <raylib.h>

void initializeFood(Food *f, int gridSize){
    f->pos.x = rand() % gridSize;
    f->pos.y = rand() % gridSize;

    f->value = 1;
}

void drawFood(Food *f){
    int foodSize = 0.5 * DIM_MULTIPLIER;
    DrawRectangle((f->pos.x + 0.25) * DIM_MULTIPLIER, (f->pos.y + 0.25) * DIM_MULTIPLIER, foodSize, foodSize, WHITE);
}