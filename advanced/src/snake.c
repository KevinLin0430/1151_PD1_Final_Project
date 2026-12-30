#include <string.h>
#include "map.h"
#include "snake.h"
#include "booster.h"

void record_snake(int *snake_row, int *snake_col, int *snake_len,int *move, int width, int height){
    *snake_len = 3;
    *move = MOVE_RIGHT;

    int start_row = height / 2;
    int start_col = (width / 2) + 1;

    for(int i = 0; i < *snake_len; i++){
        snake_row[i] = start_row;
        snake_col[i] = start_col - i;
    }
}

int snake_location(int *snake_row, int *snake_col, int snake_len, int row, int col){
    for(int i = 0; i < snake_len; i++){
        if(snake_row[i] == row && snake_col[i] == col)
            return 1;
    }
    return 0;
}

static int is_safe_exit(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int r, int c){
    if(r <= 0 || r >= height - 1 || c <= 0 || c >= width - 1)
        return 0;
    if(map[r][c] == WALL || map[r][c] == OBSTACLE || map[r][c] == PORTAL_ENTER || map[r][c] == PORTAL_EXIT)
        return 0;
    if(snake_location(snake_row, snake_col, snake_len, r, c))
        return 0;
    return 1;
}

static void teleport_through_portal(int **map, int width, int height, int *snake_row, int *snake_col,
                                    int snake_len, int dest_portal, int *move){
    int dest_r = -1, dest_c = -1;
    for(int r = 1; r < height - 1; r++){
        for(int c = 1; c < width - 1; c++){
            if(map[r][c] == dest_portal){
                dest_r = r;
                dest_c = c;
                break;
            }
        }
        if(dest_r != -1) break;
    }
    if(dest_r == -1) return;

    /* Try current direction first, then fallback to other open directions */
    int dirs[4] = {*move, MOVE_UP, MOVE_DOWN, MOVE_LEFT};
    if(*move == MOVE_LEFT) dirs[3] = MOVE_RIGHT;
    else if(*move == MOVE_UP) dirs[1] = MOVE_RIGHT;
    else if(*move == MOVE_DOWN) dirs[2] = MOVE_RIGHT;

    int dr[6] = {0, 0, -1, 1, 0, 0};
    int dc[6] = {0, 0, 0, 0, 1, -1};

    for(int i = 0; i < 4; i++){
        int d = dirs[i];
        int nr = dest_r + dr[d];
        int nc = dest_c + dc[d];
        if(is_safe_exit(map, width, height, snake_row, snake_col, snake_len, nr, nc)){
            snake_row[0] = nr;
            snake_col[0] = nc;
            *move = d;
            return;
        }
    }

    /* Fallback if surrounded: step in original direction */
    snake_row[0] = dest_r + dr[*move];
    snake_col[0] = dest_c + dc[*move];
}

void move_snake(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, 
                int *score, int *lives, float *speed_up, char *status, int *combo, float *combo_timer, float *poison_timer, float *golden_timer){
    int tail_row = snake_row[*snake_len - 1];
    int tail_col = snake_col[*snake_len - 1];

    for(int i = *snake_len - 1; i > 0; i--){
        snake_row[i] = snake_row[i - 1];
        snake_col[i] = snake_col[i - 1];
    }

    switch(*move){
        case MOVE_UP:
            snake_row[0]--;
            break;
        case MOVE_DOWN:
            snake_row[0]++;
            break;
        case MOVE_LEFT:
            snake_col[0]--;
            break;
        case MOVE_RIGHT:
            snake_col[0]++;
            break;
    }

    int cell = map[snake_row[0]][snake_col[0]];

    if(cell == PORTAL_ENTER || cell == PORTAL_EXIT){
        int dest = (cell == PORTAL_ENTER) ? PORTAL_EXIT : PORTAL_ENTER;
        teleport_through_portal(map, width, height, snake_row, snake_col, *snake_len, dest, move);
        strcpy(status, "Warped through Portal!");
        cell = map[snake_row[0]][snake_col[0]];
    }
    
    if(cell == FOOD){
        snake_row[*snake_len] = tail_row;
        snake_col[*snake_len] = tail_col;
        (*snake_len)++;

        *combo = (*combo_timer > 0.0f) ? (*combo + 1) : 1;
        if(*combo > 5){
            *combo = 5;
        }
        *combo_timer = COMBO_TIME;

        map[snake_row[0]][snake_col[0]] = EMPTY;
        (*score) += 10 * (*combo);
        random_generate_item(map, width, height, snake_row, snake_col, *snake_len, FOOD);
    }else if(cell == GOLDEN_APPLE){
        snake_row[*snake_len] = tail_row;
        snake_col[*snake_len] = tail_col;
        (*snake_len)++;

        map[snake_row[0]][snake_col[0]] = EMPTY;
        *golden_timer = 0.0f;
        int mult = (*combo > 0) ? *combo : 1;
        (*score) += 50 * mult;
        if(*combo == 0){
            *combo = 1;
        }
        *combo_timer = COMBO_TIME;
        strcpy(status, "Golden Apple! (Mega Bonus!)");
    }else if(cell == POISON_APPLE){
        map[snake_row[0]][snake_col[0]] = EMPTY;
        *poison_timer = 0.0f;
        *combo = 0;
        *combo_timer = 0.0f;
        *score = (*score >= 15) ? (*score - 15) : 0;
        if(*snake_len > 1){
            (*snake_len)--;
        }
        strcpy(status, "Poison Apple! (-15 pts, No Combo)");
    }else if(cell == BOOSTER){
        map[snake_row[0]][snake_col[0]] = EMPTY;
        (*score) += 20;
        random_generate_booster(snake_len, lives, speed_up, status);
        random_generate_item(map, width, height, snake_row, snake_col, *snake_len, BOOSTER);
    }
}

void change_direction(int *move, char key, int snake_len){
    int new_move = *move;

    if(key == 'w' || key == 'W'){
        new_move = MOVE_UP;
    }else if(key == 's' || key == 'S'){
        new_move = MOVE_DOWN;
    }else if(key == 'a' || key == 'A'){
        new_move = MOVE_LEFT;
    }else if(key == 'd' || key == 'D'){
        new_move = MOVE_RIGHT;
    }else{
        return;
    }

    if(snake_len > 1){
        if((*move == MOVE_UP && new_move == MOVE_DOWN) || (*move == MOVE_DOWN && new_move == MOVE_UP) || (*move == MOVE_RIGHT && new_move == MOVE_LEFT) || (*move == MOVE_LEFT && new_move == MOVE_RIGHT)){
            return;
        }
    }

    *move = new_move;
}

int check_collision(int **map, int *snake_row, int*snake_col, int snake_len){
    int head_row = snake_row[0];
    int head_col = snake_col[0];

    if(map[head_row][head_col] == WALL || map[head_row][head_col] == OBSTACLE)
        return 1;

    for(int i = 1; i < snake_len; i++){
        if(head_row == snake_row[i] && head_col == snake_col[i])
            return 1;
    }

    return 0;
}