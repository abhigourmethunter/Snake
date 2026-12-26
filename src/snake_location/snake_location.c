#include "snake_location.h"
#include "../grid/grid.h"
#include <stdlib.h>
#include <stdio.h>

void initializeLocationObject(SnakeLocation *locObj){
    locObj->capacity = 1;
    locObj->n = 0;
    locObj->corners = (Point*)malloc(sizeof(Point) * locObj->capacity);
    
    // hardcoded initialized start position of snake; might want to randomize it later
    locObj->head = (Point){28,10};
    locObj->tail = (Point){10,10};
}

void addCorner(SnakeLocation *locObj, Point corner){
    if( locObj->n >= locObj->capacity ){
        locObj->capacity*=2;
        locObj->corners = realloc(locObj->corners, sizeof(*(locObj->corners)) * locObj->capacity);
        
        if (locObj->corners == NULL) {
            fprintf(stderr, "Out of memory\n");
            exit(EXIT_FAILURE);
        }
    }
    
    locObj->corners[locObj->n++] = corner;

}

// private helpers -----
void removeLastCorner(SnakeLocation *locObj){
    locObj->capacity--;
    locObj->corners++;
    locObj->n--;
}

// ---------------------

Point lastCorner(SnakeLocation *locObj){
    return locObj->corners[0];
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
    if(locObj->tail.x == lastCorner(locObj).x){
        // move tail towards the last corner in y
        locObj->tail.y += ((locObj->tail.y < lastCorner(locObj).y)? 1 : -1) * snakeSpeed;
    }
    else {

        locObj->tail.x += ((locObj->tail.x < lastCorner(locObj).x)? 1 : -1) * snakeSpeed;
    }

    // pre-mod check for 'corner' placed outside grid to signal wrapping of the snake
    if((locObj->tail.y == lastCorner(locObj).y) && (locObj->tail.x == lastCorner(locObj).x)){
            // tail has reached corner, remove it
            removeLastCorner(locObj);
    }

    wrapPoint(&locObj->tail);
    
    if((locObj->tail.y == lastCorner(locObj).y) && (locObj->tail.x == lastCorner(locObj).x)){
            // tail has reached corner, remove it
            removeLastCorner(locObj);
    }
}