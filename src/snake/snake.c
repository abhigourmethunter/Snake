#include "snake.h"
#include "../grid/grid.h"
#include <raylib.h>


void initializeSnake(Snake *s){
    // hardcoded for now
    s->direction = RIGHT;
    initializeLocationObject(&s->location);
}

void updateSnake(Snake *s){
    moveSnake(s);
}

void setDirection(Snake* s, Direction dir){
    s->direction = dir;
}

void moveSnake(Snake *s){
    Point newHead = s->location.head;
    switch(s->direction){
        case UP:
        newHead.y-=SNAKE_SPEED;
        break;
        case RIGHT:
        newHead.x+=SNAKE_SPEED;
        break;
        case DOWN:
        newHead.y+=SNAKE_SPEED;
        break;
        case LEFT:
        newHead.x-=SNAKE_SPEED;
        break;
    }
    updateSnakeLocation(&s->location, newHead, SNAKE_SPEED);
}

// private helper for collideSnake()
bool isCollinear(Point a, Point b, Point p){
    if ((a.x == b.x) && (b.x == p.x)){
        if ((a.y <= p.y <= b.y) || (a.y >= p.y >= b.y)){
            return true;
        }
    }

    else if ((a.y == b.y) && (b.y == p.y)){
        if ((a.x <= p.x <= b.x) || (a.x >= p.x >= b.x)){
            return true;
        }
    }
        
    return false;
}

// can be optimized but this is a generalized function for both snake death and food placement
bool onSnake(Snake *s, Point p){
    int n = sizeof(s->location.corners)/sizeof(s->location.corners[0]);
    
    if (isCollinear(s->location.head, s->location.corners[0], p)){
        return true;
    }

    for(int i = 0; i < n - 1; i++){
        if (isCollinear(s->location.corners[i], s->location.corners[i+1], p)){
            return true;
        }
    }

    if (isCollinear(lastCorner(&s->location), s->location.tail, p)){
        return true;
    }

    return false;
}

bool biteSnake(Snake *s){
    if (onSnake(s, s->location.head)){
        return true;
    }

    return false;
}

// private helper to draw
void drawSnakeSegment(Point p1, Point p2){
    if(p1.y == p2.y) {
        if(p1.x > p2.x){p1.x+=p2.x;p2.x-=p1.x;p2.x*=-1;p1.x-=p2.x;}
        DrawRectangle(p1.x * DIM_MULTIPLIER, p1.y * DIM_MULTIPLIER, (p2.x - p1.x + 1) * DIM_MULTIPLIER, 1 * DIM_MULTIPLIER, WHITE);
    }
    else {
        if(p1.y > p2.y){p1.y+=p2.y;p2.y-=p1.y;p2.y*=-1;p1.y-=p2.y;}
        DrawRectangle(p1.x * DIM_MULTIPLIER, p1.y * DIM_MULTIPLIER, 1 * DIM_MULTIPLIER, (p2.y - p1.y + 1) * DIM_MULTIPLIER, WHITE);
    }
}

void drawSnake(Snake *s){

    if(!s->location.n){
        drawSnakeSegment(s->location.head, s->location.tail);
        return;
    }

    drawSnakeSegment(s->location.tail, s->location.corners[0]);

    for(int i=0; i<s->location.n-1;++i){
        if(s->location.corners[i].x >= GRID_SIZE || s->location.corners[i].y >= GRID_SIZE) continue;
        drawSnakeSegment(s->location.corners[i], s->location.corners[i+1]);
    }

    drawSnakeSegment(s->location.corners[(s->location.n)-1], s->location.head);

}