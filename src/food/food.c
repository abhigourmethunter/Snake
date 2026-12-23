#include "food.h"
#include <stdlib.h>
#include <raylib.h>

void initializeFood(Food *f, int gridSize){
    f->pos.x = rand() % gridSize;
    f->pos.y = rand() % gridSize;

    f->value = 1;
}

void drawFood(Food *f, int dimMultiplier){
    int foodSize = 0.5 * dimMultiplier;
    DrawRectangle((f->pos.x + 0.25) * dimMultiplier, (f->pos.y + 0.25) * dimMultiplier, foodSize, foodSize, WHITE);
}