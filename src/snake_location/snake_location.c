#include "snake_location.h"
#include "../grid/grid.h"
#include <stdlib.h>
#include <stdio.h>

void initializeLocationObject(SnakeLocation *locObj){
    locObj->capacity = 1;
    locObj->n = 0;
    locObj->f = -1;
    locObj->b = 0;
    locObj->corners = (Point*)malloc(sizeof(Point) * locObj->capacity);
    
    // hardcoded initialized start position of snake; might want to randomize it later
    locObj->head = (Point){28,10};
    locObj->tail = (Point){10,10};
}

// private ------------
int resetQueueAfterRealloc(SnakeLocation *locObj){
    if(locObj->n >= locObj->capacity) return 1;
    if (locObj->b <= locObj->f) return 0; 
    
    int oldEnd = locObj->capacity/2;
    for(int i=0; i<=locObj->f; ++i){
        locObj->corners[oldEnd + i + 1] = locObj->corners[i];
    }

    locObj->f += locObj->b + 1;

    return 0;
}

void addCorner(SnakeLocation *locObj, Point corner){
    if( locObj->n >= locObj->capacity ){
        locObj->capacity*=2;
        locObj->corners = realloc(locObj->corners, sizeof(*(locObj->corners)) * locObj->capacity);

        
        if (locObj->corners == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }

        if(resetQueueAfterRealloc(locObj)) exit(EXIT_FAILURE);
    }
    
    locObj->corners[++(locObj->f) % locObj->capacity] = corner;
    locObj->n++;
}

// private ------------
void removeLastCorner(SnakeLocation *locObj){
    locObj->b = (locObj->b + 1) % locObj->capacity;
    locObj->n--;

    if(!locObj->n){locObj->b=0; locObj->f=-1;}
}

Point lastCorner(SnakeLocation *locObj){
    return locObj->corners[locObj->b];
}

void updateSnakeLocation(SnakeLocation *locObj, Point newHead, int snakeSpeed){
    if((newHead.x >= GRID_SIZE) || (newHead.y >= GRID_SIZE) || (newHead.y < 0) || (newHead.x < 0)){
        addCorner(locObj, newHead);
        wrapPoint(&newHead);
        addCorner(locObj, newHead);
    }
    
    locObj->head = newHead;
    if(!locObj->n){
        if(locObj->tail.x == locObj->head.x){
            locObj->tail.y += ((locObj->tail.y < locObj->head.y)? 1 : -1) * snakeSpeed;
        }
        else{
            locObj->tail.x += ((locObj->tail.x < locObj->head.x)? 1 : -1) * snakeSpeed;
        }

        wrapPoint(&locObj->tail);

        return;
    }
    // move tail towards last corner
    if(locObj->tail.x == lastCorner(locObj).x) {
        locObj->tail.y += ((locObj->tail.y < lastCorner(locObj).y)? 1 : -1) * snakeSpeed;
    }
    else {
        locObj->tail.x += ((locObj->tail.x < lastCorner(locObj).x)? 1 : -1) * snakeSpeed;
    }

    // pre-mod check for 'corner' placed outside grid to signal wrapping of the snake
    if((locObj->tail.y == lastCorner(locObj).y) && (locObj->tail.x == lastCorner(locObj).x)) {
            // tail has reached corner, remove it
            removeLastCorner(locObj);
    }

    wrapPoint(&locObj->tail);
    
    if((locObj->tail.y == lastCorner(locObj).y) && (locObj->tail.x == lastCorner(locObj).x)) {
            // tail has reached corner, remove it
            removeLastCorner(locObj);
    }
}