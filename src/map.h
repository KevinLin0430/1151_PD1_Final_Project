#ifndef MAP_H
#define MAP_H

#define WALL 0
#define EMPTY 1
#define FOOD 6
#define OBSTACLE 7
#define BOOSTER 8

void set_map_size(int *width, int *height);
int **create_map(int width, int height);
void record_map(int **map, int width, int height);
void print_map_snake(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len);
void free_map(int **map, int height);
int count_block(int **map, int row, int col);
int leads_to_dead_end(int **map, int width, int height, int prev_r, int prev_c, int curr_r, int curr_c);
int is_trapped(int **map, int width, int height, int row, int col);
void random_generate_item(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type);
void play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, int *score, int target_len);
int ask_replay(void);

#endif