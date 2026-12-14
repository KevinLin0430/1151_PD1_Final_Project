#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "src/map.h"
#include "src/snake.h"
#include "src/booster.h"

int main(void){
    srand((int)time(NULL));
    
    while(1){
        int width = 0, height = 0, score = 0;

        set_map_size(&width, &height);
        printf("OK, the map size is %d * %d.\n", width - 2, height - 2);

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

        int inner_area = (width - 2) * (height - 2);
        int num_obstacle = inner_area / 12;
        int target_len = 3 + (inner_area - num_obstacle) / 2;

        for(int i = 0; i < num_obstacle; i++){
            random_generate_item(map, width, height, snake_row, snake_col, snake_len, OBSTACLE);
        }
        random_generate_item(map, width, height, snake_row, snake_col, snake_len, FOOD);
        random_generate_item(map, width, height, snake_row, snake_col, snake_len, BOOSTER);

        int replay = play_continue(map, width, height, snake_row, snake_col, &snake_len, &move, &score, target_len);

        free(snake_row);
        free(snake_col);
        free_map(map, height);

        if(replay == 0){
            break;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}