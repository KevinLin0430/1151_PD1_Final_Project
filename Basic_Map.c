#include <stdio.h>
#include <stdlib.h>

#define WALL 0
#define EMPTY 1

void set_map_size(int *width, int *height);
int **create_map(int width, int height);
void record_map(int **map, int width, int height);
void print_map(int **map, int width, int height);
void free_map(int **map, int height);

int main(){
    int width = 0, height = 0;
    
    set_map_size(&width, &height);
    printf("OK, the map size is %d * %d.\n", width, height);

    int **map = create_map(width, height);
    if(map == NULL){
        printf("Memory allocation failed!\n");
        return 1;
    }

    record_map(map, width, height);
    print_map(map, width, height);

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
            while((ch =getchar() != '\n' && ch != EOF));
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

void print_map(int **map, int width, int height){
    for(int r = 0; r < height; r++){
        for(int c = 0; c < width; c++){
            if (map[r][c] == WALL){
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