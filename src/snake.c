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

void move_snake(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int move, int *score, int *lives, int *speed_up, char *status){
    int tail_row = snake_row[*snake_len - 1];
    int tail_col = snake_col[*snake_len - 1];

    for(int i = *snake_len - 1; i > 0; i--){
        snake_row[i] = snake_row[i - 1];
        snake_col[i] = snake_col[i - 1];
    }

    switch(move){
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

    if(map[snake_row[0]][snake_col[0]] == FOOD){
        snake_row[*snake_len] = tail_row;
        snake_col[*snake_len] = tail_col;
        (*snake_len)++;

        map[snake_row[0]][snake_col[0]] = EMPTY;
        (*score) += 10;
        random_generate_item(map, width, height, snake_row, snake_col, *snake_len, FOOD);
    }else if(map[snake_row[0]][snake_col[0]] == BOOSTER){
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