#ifndef SNAKE_LOC
#define SNAKE_LOC

#include "../models/point.h"

// -----------------------------

typedef struct snakeLocation{
    
    Point head;
    Point tail;

    //  -- circular queue of all corners --
    int capacity;       // capacity of corners curciular queue
    int n;              // number of corners
    int f;              // front
    int b;              // back
    Point *corners;

}SnakeLocation;

// -----------------------------

void initializeLocationObject(SnakeLocation *locObj);
void addCorner(SnakeLocation *locObj, Point corner);
void updateSnakeLocation(SnakeLocation *locObj, Point newHead, int snakeSpeed);
Point lastCorner(SnakeLocation *locObj);

#endif