#ifndef SNAKE_H
#define SNAKE_H

#define MOVE_UP 2
#define MOVE_DOWN 3
#define MOVE_RIGHT 4
#define MOVE_LEFT 5

void record_snake(int *snake_row, int *snake_col, int *snake_len, int *move, int width, int height);
int snake_location(int *snake_row, int *snake_col, int snake_len, int row, int col);
void move_snake(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, 
                int *score, int *lives, float *speed_up, char *status, int *combo, float *combo_timer, float *poison_timer, float *golden_timer);
void change_direction(int *move, char key, int snake_len);
int check_collision(int **map, int *snake_row, int*snake_col, int snake_len);

#endif