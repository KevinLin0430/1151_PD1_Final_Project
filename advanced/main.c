#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/map.h"
#include "src/snake.h"
#include "src/booster.h"
#include "raylib.h"

int main(void){
    srand((int)time(NULL));

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(960, 680, "Snake Game - PD1 Final Project");
    SetTargetFPS(60);
    
    int inner_w = 12;
    int inner_h = 12;
    int skin_id = 0;
    int hat_id = 0;
    float volume = 0.8f;
    int muted = 0;
    int high_score = load_high_score();
    int screen_mode = SCREEN_TITLE;

    while(1){
        int width = inner_w + 2;
        int height = inner_h + 2;
        int score = 0;

        int **map = create_map(width, height);
        if(map == NULL){
            printf("Memory allocation failed!\n");
            return 1;
        }

        record_map(map, width, height);

        int *snake_row = (int *)malloc(width * height * sizeof(int));
        int *snake_col = (int *)malloc(width * height * sizeof(int));
        if(snake_row == NULL || snake_col == NULL){
            printf("Snake memory allocation failed!\n");
            free(snake_row);
            free(snake_col);
            free_map(map, height);
            return 1;
        }

        int snake_len = 0;
        int move = MOVE_RIGHT;
        record_snake(snake_row, snake_col, &snake_len, &move, width, height);

        int inner_area = inner_w * inner_h;
        int num_obstacle = inner_area / 12;
        int target_len = 3 + (inner_area - num_obstacle) / 2;

        for(int i = 0; i < num_obstacle; i++){
            random_generate_item(map, width, height, snake_row, snake_col, snake_len, OBSTACLE);
        }
        random_generate_item(map, width, height, snake_row, snake_col, snake_len, FOOD);
        random_generate_item(map, width, height, snake_row, snake_col, snake_len, BOOSTER);

        int replay = play_continue(map, width, height, snake_row, snake_col, &snake_len,
                                   &move, &score, target_len,
                                   &inner_w, &inner_h, &skin_id, &hat_id,
                                   &volume, &muted, &high_score, &screen_mode);

        free(snake_row);
        free(snake_col);
        free_map(map, height);

        if(replay == 0){
            break;
        }
    }

    CloseWindow();
    printf("Thanks for playing!\n");
    return 0;
}