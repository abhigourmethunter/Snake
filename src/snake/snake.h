#ifndef SNAKE
#define SNAKE

#include "../models/direction.h"
#include "../snake_location/snake_location.h"
#include <stdbool.h>

// -----------------------------

#define SNAKE_THICKNESS 10

typedef struct snake{
    Direction direction;
    SnakeLocation location;
} Snake;


// -----------------------------

void initializeSnake(Snake *s);
void setDirection(Snake *s, Direction dir);
void moveSnake(Snake *s, Direction dir);
bool collideSnake(Snake *s, Point p);
bool biteSnake(Snake *s);
void drawSnake(Snake *s, int dimMultiplier);

#endif