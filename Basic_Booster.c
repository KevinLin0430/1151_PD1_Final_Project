#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WALL 0
#define EMPTY 1
#define MOVE_UP 2
#define MOVE_DOWN 3
#define MOVE_RIGHT 4
#define MOVE_LEFT 5
#define FOOD 6
#define OBSTACLE 7
#define BOOSTER 8

void set_map_size(int *width, int *height);
int **create_map(int width, int height);
void record_map(int **map, int width, int height);
void print_map_snake(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len);
void free_map(int **map, int height);

void record_snake(int *snake_row, int *snake_col, int *snake_len, int *move, int width, int height);
int snake_location(int *snake_row, int *snake_col, int snake_len, int row, int col);
void move_snake(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int move, int *score, int *lives, int *speed_up, char *status);
void change_direction(int *move, char key, int snake_len);

int count_block(int **map, int row, int col);
void random_generate_item(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type);
int check_collision(int **map, int *snake_row, int*snake_col, int snake_len);

void play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, int *score, int target_len);
int ask_replay(void);

void speed_booster(int *snake_len, int *lives, int *speed_up, char *status);
void size_reducer(int *snake_len, int *lives, int *speed_up, char *status);
void extra_life(int *snake_len, int *lives, int *speed_up, char *status);
void random_generate_booster(int *snake_len, int *lives, int *speed_up, char *status);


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

        play_continue(map, width, height, snake_row, snake_col, &snake_len, &move, &score, target_len);

        free(snake_row);
        free(snake_col);
        free_map(map, height);

        if(ask_replay() == 0){
            break;
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}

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
        if((item_type == FOOD || item_type == BOOSTER) && count_block(map, row, col) >=3)
            continue;

        map[row][col] = item_type;
        break;
    }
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

void speed_booster(int *snake_len, int *lives, int *speed_up, char *status){
    (void)snake_len;
    (void)lives;
    *speed_up += 5;
    strcpy(status, "Speed Booster! (Speed UP)");
}

void size_reducer(int *snake_len, int *lives, int *speed_up, char *status){
    (void)lives;
    (void)speed_up;
    if(*snake_len > 2){
        *snake_len -= 2;
    }else if(*snake_len > 1){
        *snake_len = 1;
    }
    strcpy(status, "Size Reducer! (Snake length shortened)");
}

void extra_life(int *snake_len, int *lives, int *speed_up, char *status){
    (void)snake_len;
    (void)speed_up;
    (*lives)++;
    strcpy(status, "Extra Life! (Life +1)");
}

void random_generate_booster(int *snake_len, int *lives, int *speed_ups, char *status){
    void(*booster[3])(int *, int *, int *, char *) = {
        speed_booster, size_reducer, extra_life
    };
    int choice = rand() % 3;
    booster[choice](snake_len, lives, speed_ups, status);
}