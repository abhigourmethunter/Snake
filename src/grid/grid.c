#include "grid.h"


int DIM_MULTIPLIER;

void initializeGrid(int windowSize){
    DIM_MULTIPLIER = windowSize / GRID_SIZE;
}

void wrapPoint(Point *p){
    p->x += GRID_SIZE * (p->x < 0);
    p->y += GRID_SIZE * (p->y < 0);
    p->x%=GRID_SIZE;
    p->y%=GRID_SIZE;
}