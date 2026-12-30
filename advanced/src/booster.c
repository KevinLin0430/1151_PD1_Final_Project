#include <stdlib.h>
#include <string.h>
#include "booster.h"
#include "map.h"

void speed_booster(int *snake_len, int *lives, float *speed_up, char *status){
    (void)snake_len;
    (void)lives;
    *speed_up += SPEED_BOOST_TIME;
    strcpy(status, "Speed Booster! (Speed UP)");
}

void size_reducer(int *snake_len, int *lives, float *speed_up, char *status){
    (void)lives;
    (void)speed_up;
    if(*snake_len > 2){
        *snake_len -= 2;
    }else if(*snake_len > 1){
        *snake_len = 1;
    }
    strcpy(status, "Size Reducer! (Snake length shortened)");
}

void extra_life(int *snake_len, int *lives, float *speed_up, char *status){
    (void)snake_len;
    (void)speed_up;
    (*lives)++;
    strcpy(status, "Extra Life! (Life +1)");
}

void random_generate_booster(int *snake_len, int *lives, float *speed_ups, char *status){
    void(*booster[3])(int *, int *, float *, char *) = {
        speed_booster, size_reducer, extra_life
    };
    int choice = rand() % 3;
    booster[choice](snake_len, lives, speed_ups, status);
}