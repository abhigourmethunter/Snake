#ifndef FOOD
#define FOOD

#include "../models/point.h"
#include <stdbool.h>

typedef struct food{
    int value;
    Point pos;
} Food;

void initializeFood(Food *f, int gridSize);
void drawFood(Food *f, int dimMultiplier);

#endif