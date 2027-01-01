#include "snake.h"
#include "../grid/grid.h"
#include <raylib.h>


void initializeSnake(Snake *s){
    // hardcoded for now
    s->direction = RIGHT;
    initializeLocationObject(&s->location);
}

void setDirection(Snake* s, int keyPressed){
    bool corner=false;

    switch(keyPressed){
        case KEY_UP:
            if(s->direction != DOWN){s->direction = UP; corner = true;}
        break;
        case KEY_DOWN:
            if(s->direction != UP){s->direction = DOWN; corner = true;}
        break;
        case KEY_LEFT:
            if(s->direction != RIGHT){s->direction = LEFT; corner = true;}
        break;
        case KEY_RIGHT:
            if(s->direction != LEFT){s->direction = RIGHT; corner = true;}
        break;
        default:
        break;
    }

    if(corner)addCorner(&s->location, s->location.head);
}

void updateSnake(Snake *s){
    setDirection(s, GetKeyPressed());
    moveSnake(s);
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

    drawSnakeSegment(s->location.tail, s->location.corners[s->location.b]);

    for (int i = s->location.b, next; i != s->location.f; i = next) {
        next = i + 1;
        if (next == s->location.capacity) next = 0;

        if ( (s->location.corners[i].x >= GRID_SIZE ) ||
             (s->location.corners[i].y >= GRID_SIZE ) ||
             (s->location.corners[i].y < 0          ) ||
             (s->location.corners[i].x < 0          )   ) continue;

        drawSnakeSegment(s->location.corners[i], s->location.corners[next]);
    }

    drawSnakeSegment(s->location.corners[s->location.f], s->location.head);

}