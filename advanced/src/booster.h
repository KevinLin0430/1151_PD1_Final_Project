#ifndef BOOSTER_H
#define BOOSTER_H

void speed_booster(int *snake_len, int *lives, float *speed_up, char *status);
void size_reducer(int *snake_len, int *lives, float *speed_up, char *status);
void extra_life(int *snake_len, int *lives, float *speed_up, char *status);
void random_generate_booster(int *snake_len, int *lives, float *speed_up, char *status);

#endif