#include "snake.h"
#include <raylib.h>


void initializeSnake(Snake *s){
    // hardcoded for now
    s->direction = LEFT;
    initializeLocationObject(&s->location);
}
void setDirection(Snake* s, Direction dir){
    s->direction = dir;
}

void moveSnake(Snake *s, Direction dir){
    Point newHead = s->location.head;
    switch(dir){
        case UP:
        newHead.y--;
        break;
        case RIGHT:
        newHead.x++;
        break;
        case DOWN:
        newHead.y++;
        break;
        case LEFT:
        newHead.x--;
        break;
    }   
    updateSnakeLocation(&s->location, newHead);
}

// private helper for collideSnake()
bool isCollinear(Point a, Point b, Point p){
    if (a.x == b.x == p.x){
        if ((a.y <= p.y <= b.y) || (a.y >= p.y >= b.y)){
            return true;
        }
    }

    else if (a.y == b.y == p.y){        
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

    if (isCollinear(s->location.corners[n-1], s->location.tail, p)){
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


// flips the orientation to prepare for next segment...
// might be less atmoic but it is just easier than flipping after every call to this function
void drawSnakeSegment(Point p1, Point p2, bool *horizontal, int dimMultiplier){
    if(*horizontal) {
        if(p1.x > p2.x){p1.x+=p2.x;p2.x-=p1.x;p2.x*=-1;p1.x-=p2.x;}
        DrawRectangle(p1.x * dimMultiplier, p1.y * dimMultiplier, (p2.x - p1.x) * dimMultiplier, 1 * dimMultiplier, WHITE);
    }
    else {
        if(p1.y > p2.y){p1.y+=p2.y;p2.y-=p1.y;p2.y*=-1;p1.y-=p2.y;}
        DrawRectangle(p1.x * dimMultiplier, p1.y * dimMultiplier, 1 * dimMultiplier, (p2.y - p1.y) * dimMultiplier, WHITE);
    }

    *horizontal = !(*horizontal);
}
// THIS IS COMPLETELY WRONG FOR NOW BUT WE WILL IMPLEMENT THIS NEXT.
// I MIGHT HAVE TO DO SOMETHING STUPID LIKE CHECK THE ORIENTATION OF THE LINE TO DECIDE
// IF THE LENGTH SHOULD BE 1 OR THE WIDTH.
void drawSnake(Snake *s, int dimMultiplier){
    bool horizontal = s->location.head.y == s->location.corners[0].y;

    if(!s->location.n){
        drawSnakeSegment(s->location.head, s->location.tail, &horizontal, dimMultiplier);
        return;
    }

    drawSnakeSegment(s->location.head, s->location.corners[0], &horizontal, dimMultiplier);

    for(int i=0; i<s->location.n-1;++i){
        drawSnakeSegment(s->location.corners[i], s->location.corners[i+1], &horizontal, dimMultiplier);
    }

    drawSnakeSegment(s->location.corners[(s->location.n)-1], s->location.tail, &horizontal, dimMultiplier);

}