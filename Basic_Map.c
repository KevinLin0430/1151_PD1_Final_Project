#include <stdio.h>
#include <stdlib.h>

#define WALL 0
#define EMPTY 1
#define MOVE_UP 2
#define MOVE_DOWN 3
#define MOVE_RIGHT 4
#define MOVE_LEFT 5

void set_map_size(int *width, int *height);
int **create_map(int width, int height);
void record_map(int **map, int width, int height);
void print_map_snake(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len);
void free_map(int **map, int height);

void record_snake(int *snake_row, int *snake_col, int *snake_len, int *move, int width, int height);
int snake_location(int *snake_row, int *snake_col, int snake_len, int row, int col);
void move_snake(int *snake_row, int *snake_col, int snake_len, int move);
void change_direction(int *move, char key);

int main(void){
    int width = 0, height = 0;
    
    set_map_size(&width, &height);
    printf("OK, the map size is %d * %d.\n", width, height);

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

    printf("\n----- 1. Initial State (Facing RIGHT) -----\n");
    print_map_snake(map, width, height, snake_row, snake_col, snake_len);

    change_direction(&move, 'a');
    move_snake(snake_row, snake_col, snake_len, move);
    printf("\n----- 2. Pressed 'a' -----\n");
    print_map_snake(map, width, height, snake_row, snake_col, snake_len);

    change_direction(&move, 's');
    move_snake(snake_row, snake_col, snake_len, move);
    printf("\n----- 3. Pressed 's' -----\n");
    print_map_snake(map, width, height, snake_row, snake_col, snake_len);

    free(snake_row);
    free(snake_col);
    free_map(map, height);

    return 0;
}

void set_map_size(int *width, int *height){
    while(1){
        printf("Please enter the map size(ex:5 5): ");

        if(scanf("%d %d", width, height) == 2 && *width >= 5 && *height >= 5){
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
            }else{
                printf(".");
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

void move_snake(int *snake_row, int *snake_col, int snake_len, int move){
    for(int i = snake_len - 1; i > 0; i--){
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
}

void change_direction(int *move, char key){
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

    if((*move == MOVE_UP && new_move == MOVE_DOWN) || (*move == MOVE_DOWN && new_move == MOVE_UP) || (*move == MOVE_RIGHT && new_move == MOVE_LEFT) || (*move == MOVE_LEFT && new_move == MOVE_RIGHT)){
        return;
    }

    *move = new_move;
}