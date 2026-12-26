#ifndef GRID
#define GRID

#include "../models/point.h"
#define GRID_SIZE 50

extern int DIM_MULTIPLIER;

void initializeGrid(int windowSize);
void wrapPoint(Point *p);

#endif