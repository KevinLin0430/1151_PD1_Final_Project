#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h"
#include "snake.h"

void set_map_size(int *width, int *height){
    while(1){
        printf("Please enter the map size(ex:5 5): ");

        if(scanf("%d %d", width, height) == 2 && *width >= 5 && *height >= 5){
            *width += 2;
            *height += 2;
            break;
        }else{
            printf("Invalid format or size(min 5 * 5), please try again.\n");
            int ch;
            while((ch =getchar()) != '\n' && ch != EOF);
        }
    }
}

int **create_map(int width, int height){
    int **map = (int **)malloc(height * sizeof(int *));
    if (map == NULL){
        return NULL;
    }

    for(int r = 0; r < height; r++){
        map[r] = (int *)malloc(width * sizeof(int));
        if(map[r] == NULL){
            for(int i = 0; i < r; i++){
                free(map[i]);
            }
            free(map);
            return NULL;
        }
    }

    return map;
}

void record_map(int **map, int width, int height){
    for(int r = 0; r < height; r++){
        for(int c = 0; c < width; c++){
            if(r == 0 || r == height - 1 || c == 0 || c == width - 1){
                map[r][c] = WALL;
            }else{
                map[r][c] = EMPTY;
            }
        }
    }
}

void print_map_snake(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len){
    for(int r = 0; r < height; r++){
        for(int c = 0; c < width; c++){
            if(r == snake_row[0] && c == snake_col[0]){
                printf("@");
            }else if(snake_location(snake_row, snake_col, snake_len, r, c)){
                printf("o");
            }else if(map[r][c] == WALL){
                printf("#");
            }else if(map[r][c] == EMPTY){
                printf(".");
            }else if(map[r][c] == FOOD){
                printf("*");
            }else if(map[r][c] == OBSTACLE){
                printf("X");
            }else if(map[r][c] == BOOSTER){
                printf("?");
            }
        }
        printf("\n");
    }
}

void free_map(int **map, int height){
    for(int r = 0; r < height; r++){
        free(map[r]);
    }
    
    free(map);
}

int count_block(int **map, int row, int col){
    int block = 0;
    if(map[row - 1][col] == WALL || map[row - 1][col] == OBSTACLE)
        block++;
    if(map[row + 1][col] == WALL || map[row + 1][col] == OBSTACLE)
        block++;
    if(map[row][col - 1] == WALL || map[row][col - 1] == OBSTACLE)
        block++;
    if(map[row][col + 1] == WALL || map[row][col + 1] == OBSTACLE)
        block++;

    return block;
}

int leads_to_dead_end(int **map, int width, int height, int pre_row, int pre_col, int new_row, int new_col){
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int steps = 0;

    while(steps < width * height){
        int blocks = count_block(map, new_row, new_col);
        if(blocks >= 3) return 1;
        if(blocks <= 1) return 0;

        int move = 0;
        for(int i = 0; i < 4; i++){
            int now_row = new_row + dr[i];
            int now_col = new_col + dc[i];
            if(now_row == pre_row && now_col == pre_col)
                continue;
            if(map[now_row][now_col] != WALL && map[now_row][now_col] != OBSTACLE){
                pre_row = new_row;
                pre_col = new_col;
                new_row = now_row;
                new_col = now_col;
                move = 1;
                break;
            }
        }
        if(!move)
            return 1;
        steps++;
    }
    return 0;
}

int is_trapped(int **map, int width, int height, int row, int col){
    int blocks = count_block(map, row, col);
    if(blocks >= 3)
        return 1;
    if(blocks <= 1)
        return 0;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for(int i = 0; i < 4; i++){
        int now_row = row + dr[i];
        int now_col = col + dc[i];
        if(map[now_row][now_col] != WALL && map[now_row][now_col] != OBSTACLE){
            if(leads_to_dead_end(map, width, height, row, col, now_row, now_col)){
                return 1;
            }
        }
    }
    return 0;
}

void random_generate_item(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type){
    int row, col;
    int try = 0;

    while(try < (width * height)){
        try++;
        row = rand() % (height - 2) + 1;
        col = rand() % (width - 2) + 1;

        if(map[row][col] != EMPTY || snake_location(snake_row, snake_col, snake_len, row, col))
            continue;
        if(item_type == OBSTACLE && row == snake_row[0] && col > snake_col[0] && col <= snake_col[0] + 2)
            continue;
        if((item_type == FOOD || item_type == BOOSTER) && is_trapped(map, width, height, row, col))
            continue;

        map[row][col] = item_type;
        break;
    }
}

void play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, int *score, int target_len){
    char a;
    int lives = 1;
    int speed_up = 1;
    char status[64] = "None";

    while(1){
        printf("\n---Score: %d | Length: %d | Lives: %d | Speed: %s ---\n", *score, *snake_len, lives, (speed_up > 1) ? "FAST" : "NORMAL");
        printf("Last Booster: %s\n", status);
        print_map_snake(map, width, height, snake_row, snake_col, *snake_len);

        printf("MOVE(W/A/S/D) or ENTER 'Z' to quit: ");
        if((scanf(" %c", &a) != 1)){
            break;
        }
        if(a == 'z' || a == 'Z'){
            printf("Exit.\n");
            break;
        }
        if(speed_up > 1){
            speed_up--;
        }

        change_direction(move, a, *snake_len);
        move_snake(map, width, height, snake_row, snake_col, snake_len, *move, score, &lives, &speed_up, status);

        if(check_collision(map, snake_row, snake_col, *snake_len)){
            if(lives > 1){
                lives--;
                strcpy(status, "Extra Life used! Restart at center.");
                record_snake(snake_row, snake_col, snake_len, move, width, height);
                for(int i = 0; i < *snake_len; i++){
                    if(map[snake_row[i]][snake_col[i]] == OBSTACLE){
                        map[snake_row[i]][snake_col[i]] = EMPTY;
                    }
                }
                continue;
            }else{
                printf("\n---Score: %d | Length: %d---\n", *score, *snake_len);
                print_map_snake(map, width, height, snake_row, snake_col, *snake_len);
                printf("GAME OVER!\n");
                break;
            }
        }

        if(*snake_len >= target_len){
            printf("\n---Score: %d | Length: %d---\n", *score, *snake_len);
            print_map_snake(map, width, height, snake_row, snake_col, *snake_len);
            printf("YOU WIN!\n");
            break;
        }
    }
}

int ask_replay(void){
    char choice;
    while(1){
        printf("\nDo you want to play again? (y/n): ");
        if(scanf(" %c", &choice) == 1){
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF);

            if(choice == 'y' || choice == 'Y'){
                return 1;
            }else if(choice == 'n' || choice == 'N'){
                return 0;
            }
        }
        printf("Invalid input. Please enter 'y' or 'n'.\n");
    }
}