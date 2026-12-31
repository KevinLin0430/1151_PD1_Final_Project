#ifndef MAP_H
#define MAP_H

#define WALL 0
#define EMPTY 1
#define FOOD 6
#define OBSTACLE 7
#define BOOSTER 8
#define POISON_APPLE 9
#define GOLDEN_APPLE 10
#define COMBO_TIME 3.0f
#define LEVEL_UP_SCORE 100
#define PORTAL_ENTER 11
#define PORTAL_EXIT 12
#define SPEED_BOOST_TIME 5.0f
#define SCREEN_TITLE 13
#define SCREEN_SETTINGS 14
#define SCREEN_SKINS 15
#define SCREEN_HOWTO 16
#define SCREEN_PLAYING 17

int **create_map(int width, int height);
void record_map(int **map, int width, int height);
void free_map(int **map, int height);
int count_block(int **map, int row, int col);
int leads_to_dead_end(int **map, int width, int height, int prev_r, int prev_c, int curr_r, int curr_c);
int is_trapped(int **map, int width, int height, int row, int col);
void random_generate_item(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type);
int random_generate_item_time(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type, int *out_row, int *out_col);
int play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len,int *move, int *score, int target_len,
                  int *inner_w, int *inner_h, int *skin_id, int *hat_id,float *volume, int *muted, int *high_score, int *screen_mode);
int spawn_safe_obstacle(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len);
void spawn_portals(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len);
int load_high_score(void);
void save_high_score(int score);

#endif