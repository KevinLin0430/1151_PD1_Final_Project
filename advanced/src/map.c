#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "map.h"
#include "snake.h"
#include "raylib.h"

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

static void draw_map(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len,
                            int display_dir, int score, int target_len, int lives, int speed_up,
                            const char *status, int one_block_size, int offset_x, int head_display,
                            int combo, float combo_timer, float poison_timer, float golden_timer, int level, float level_up_timer){
    Color lv_color = (level_up_timer > 0.0f) ? GOLD : SKYBLUE;
    DrawText(TextFormat("LV %d", level), 16, 10, 18, lv_color);
    DrawText(TextFormat("Score: %d  |  Length: %d/%d  |  Lives: %d  |  Speed: %s",
                        score, snake_len, target_len, lives, (speed_up > 1) ? "FAST" : "NORMAL"), 16, 12, 18, RAYWHITE);
    DrawText(TextFormat("Booster: %s", status), 16, 36, 16, (speed_up > 1) ? SKYBLUE : LIGHTGRAY);

    if(combo > 0 && combo_timer > 0.0f){
        Color combo_col = (combo >= 3) ? GOLD : ORANGE;
        DrawText(TextFormat("COMBO x%d", combo), 395, 10, 18, combo_col);
        DrawRectangleLines(395, 34, 125, 14, combo_col);
        int bar_w = (int)(121.0f * (combo_timer / COMBO_TIME));
        if(bar_w < 0) bar_w = 0;
        DrawRectangle(397, 36, bar_w, 10, combo_col);
    }else{
        DrawText("COMBO x1", 395, 10, 18, GRAY);
        DrawRectangleLines(395, 34, 125, 14, DARKGRAY);
    }

    for(int r = 0; r < height; r++){
        for(int c = 0; c < width; c++){
            int x = offset_x + c * one_block_size;
            int y = head_display + r * one_block_size;

            if(map[r][c] == WALL){
                DrawRectangle(x, y, one_block_size, one_block_size, (Color){65, 75, 92, 255});
                DrawRectangleLines(x, y, one_block_size, one_block_size, (Color){45, 52, 64, 255});
            }else{
                Color floor_color = ((r + c) % 2 == 0) ? (Color){32, 38, 48, 255} : (Color){38, 45, 56, 255};
                DrawRectangle(x, y, one_block_size, one_block_size, floor_color);

                if(map[r][c] == OBSTACLE){
                    DrawRectangle(x + 2, y + 2, one_block_size - 4, one_block_size - 4, (Color){190, 95, 45, 255});
                }else if(map[r][c] == FOOD){
                    DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.35f, RED);
                }else if(map[r][c] == BOOSTER){
                    DrawRectangle(x + 4, y + 4, one_block_size - 8, one_block_size - 8, GOLD);
                    DrawText("?", x + one_block_size / 2 - 4, y + one_block_size / 2 - 8, 16, BLACK);
                }else if(map[r][c] == POISON_APPLE){
                    if(poison_timer > 2.5f || ((int)(poison_timer * 8.0f) % 2 == 0)){
                        DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.35f, PURPLE);
                        DrawText("!", x + one_block_size / 2 - 2, y + one_block_size / 2 - 7, 14, WHITE);
                    }
                }else if(map[r][c] == GOLDEN_APPLE){
                    if(golden_timer > 2.5f || ((int)(golden_timer * 8.0f) % 2 == 0)){
                        DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.38f, GOLD);
                        DrawCircle(x + one_block_size / 2 - 3, y + one_block_size / 2 - 3, one_block_size * 0.10f, RAYWHITE);
                    }
                }else if(map[r][c] == PORTAL_ENTER || map[r][c] == PORTAL_EXIT){
                    float pulse = 0.34f + 0.06f * (float)sin(GetTime() * 6.0);
                    Color outer = (map[r][c] == PORTAL_ENTER) ? SKYBLUE : ORANGE;
                    Color inner = (map[r][c] == PORTAL_ENTER) ? DARKBLUE : MAROON;
                    const char *tag = (map[r][c] == PORTAL_ENTER) ? "ENTER" : "EXIT";
                    DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * pulse, outer);
                    DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.22f, inner);
                    DrawText(tag, x + one_block_size / 2 - 4, y + one_block_size / 2 - 7, 14, RAYWHITE);
                }
            }
        }
    }

    Color body_color = (speed_up > 1) ? SKYBLUE : GREEN;
    Color head_color = (speed_up > 1) ? YELLOW : LIME;

    for(int i = snake_len - 1; i >= 1; i--){
        int x = offset_x + snake_col[i] * one_block_size;
        int y = head_display + snake_row[i] * one_block_size;
        DrawRectangle(x + 1, y + 1, one_block_size - 2, one_block_size - 2, body_color);
    }

    int head_x = offset_x + snake_col[0] * one_block_size;
    int head_y = head_display + snake_row[0] * one_block_size;
    DrawRectangle(head_x + 1, head_y + 1, one_block_size - 2, one_block_size - 2, head_color);

    float eye_r = one_block_size * 0.11f;
    float e1_x = head_x + one_block_size * 0.5f, e1_y = head_y + one_block_size * 0.5f;
    float e2_x = e1_x, e2_y = e1_y;

    if(display_dir == MOVE_UP){
        e1_x = head_x + one_block_size * 0.28f; e1_y = head_y + one_block_size * 0.28f;
        e2_x = head_x + one_block_size * 0.72f; e2_y = head_y + one_block_size * 0.28f;
    }else if(display_dir == MOVE_DOWN){
        e1_x = head_x + one_block_size * 0.28f; e1_y = head_y + one_block_size * 0.72f;
        e2_x = head_x + one_block_size * 0.72f; e2_y = head_y + one_block_size * 0.72f;
    }else if(display_dir == MOVE_LEFT){
        e1_x = head_x + one_block_size * 0.28f; e1_y = head_y + one_block_size * 0.28f;
        e2_x = head_x + one_block_size * 0.28f; e2_y = head_y + one_block_size * 0.72f;
    }else{
        e1_x = head_x + one_block_size * 0.72f; e1_y = head_y + one_block_size * 0.28f;
        e2_x = head_x + one_block_size * 0.72f; e2_y = head_y + one_block_size * 0.72f;
    }

    DrawCircle((int)e1_x, (int)e1_y, eye_r, BLACK);
    DrawCircle((int)e2_x, (int)e2_y, eye_r, BLACK);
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

int random_generate_item_time(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len, int item_type, int *out_row, int *out_col){
    int row, col;
    int try = 0;

    while(try < (width * height)){
        try++;
        row = rand() % (height - 2) + 1;
        col = rand() % (width - 2) + 1;

        if(map[row][col] != EMPTY || snake_location(snake_row, snake_col, snake_len, row, col))
            continue;
        if(item_type == POISON_APPLE && abs(row - snake_row[0]) + abs(col - snake_col[0]) <= 2)
            continue;
        if(item_type == GOLDEN_APPLE && is_trapped(map, width, height, row, col))
            continue;

        map[row][col] = item_type;
        *out_row = row;
        *out_col = col;
        return 1;
    }
    return 0;
}

int play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len, int *move, int *score, int target_len){
    int one_block_size = 36;
    if(width > 18 || height > 14){
        one_block_size = 26;
    }
    int hud_height = 64;
    int board_w = width * one_block_size;
    int win_w = (board_w < 540) ? 540 : board_w;
    int win_h = hud_height + height * one_block_size;
    int offset_x = (win_w - board_w) / 2;

    InitWindow(win_w, win_h, "Snake Game - PD1 Final Project");
    SetTargetFPS(60);

    int lives = 1;
    int level = 1;
    float level_up_timer = 0.0f;
    int speed_up = 1;
    char status[64] = "None";
    int dir_queue[2];
    int queue_count = 0;
    float move_timer = 0.0f;
    int is_started = 0;
    int game_state = 0;
    int replay = 0;
    int combo = 0;
    float combo_timer = 0.0f;
    int poison_row = -1, poison_col = -1;
    float poison_timer = 0.0f;
    int golden_row = -1, golden_col = -1;
    float golden_timer = 0.0f;
    float special_apple_duration = 4.0f;

    spawn_portals(map, width, height, snake_row, snake_col, *snake_len);

    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        float base_interval = 0.26f - (level - 1) * 0.02f;
        if(base_interval < 0.12f){
            base_interval = 0.12f;
        }
        float step_interval = (speed_up > 1) ? (base_interval * 0.55f) : base_interval;

        if(game_state == 0){
            char key = 0;
            if(IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))
                key = 'w';
            else if(IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))
                key = 's';
            else if(IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))
                key = 'a';
            else if(IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT))
                key = 'd';

            if(key != 0){
                if(!is_started){
                    if(key == 'w' || key == 's' || key == 'd' || (key == 'a' && *snake_len == 1)){
                        is_started = 1;
                        int temp_move = *move;
                        change_direction(&temp_move, key, *snake_len);
                        if(temp_move != *move){
                            dir_queue[0] = temp_move;
                            queue_count = 1;
                        }
                        move_timer = step_interval;
                    }
                }else if(queue_count < 2){
                    int base_dir = (queue_count == 0) ? *move : dir_queue[queue_count - 1];
                    int temp_move = base_dir;
                    change_direction(&temp_move, key, *snake_len);

                    if(temp_move != base_dir){
                        dir_queue[queue_count] = temp_move;
                        queue_count++;

                        if(queue_count == 1 && move_timer >= step_interval * 0.5f){
                            move_timer = step_interval;
                        }
                    }
                }
            }

            if(is_started){
                if(level_up_timer > 0.0f){
                    level_up_timer -= dt;
                    if(level_up_timer < 0.0f) level_up_timer = 0.0f;
                }
                if(combo_timer > 0.0f){
                    combo_timer -= dt;
                    if(combo_timer <= 0.0f){
                        combo_timer = 0.0f;
                        combo = 0;
                    }
                }
                if(poison_timer > 0.0f){
                    poison_timer -= dt;
                    if(poison_timer <= 0.0f){
                        poison_timer = 0.0f;
                        if(poison_row >= 0 && map[poison_row][poison_col] == POISON_APPLE){
                            map[poison_row][poison_col] = EMPTY;
                        }
                    }
                }
                if(golden_timer > 0.0f){
                    golden_timer -= dt;
                    if(golden_timer <= 0.0f){
                        golden_timer = 0.0f;
                        if(golden_row >= 0 && map[golden_row][golden_col] == GOLDEN_APPLE){
                            map[golden_row][golden_col] = EMPTY;
                        }
                    }
                }
                if(poison_timer <= 0.0f && golden_timer <= 0.0f){
                    special_apple_duration -= dt;
                    if(special_apple_duration <= 0.0f){
                        int spawn_golden = rand() % 2;
                        int spawned = 0;

                        if(spawn_golden){
                            if(random_generate_item_time(map, width, height, snake_row, snake_col, *snake_len, GOLDEN_APPLE, &golden_row, &golden_col)){
                                golden_timer = 8.0f;
                                strcpy(status, "Golden Apple appeared! (Hurry!)");
                                spawned = 1;
                            }
                        }else{
                            if(random_generate_item_time(map, width, height, snake_row, snake_col, *snake_len, POISON_APPLE, &poison_row, &poison_col)){
                                poison_timer = 8.0f;
                                spawned = 1;
                            }
                        }

                        special_apple_duration = spawned ? 4.5f : 2.0f;
                    }
                }
                
                
                move_timer += dt;

                if(move_timer >= step_interval){
                    move_timer = 0.0f;
                    if(speed_up > 1){
                        speed_up--;
                    }
                    if(queue_count > 0){
                        *move = dir_queue[0];
                        dir_queue[0] = dir_queue[1];
                        queue_count--;
                    }

                    int pre_move = *move;
                    move_snake(map, width, height, snake_row, snake_col, snake_len, move, score, &lives, &speed_up, status, &combo, &combo_timer, &poison_timer, &golden_timer);
                    if(*move != pre_move){
                        queue_count = 0;
                    }

                    int target_level = (*score / LEVEL_UP_SCORE) + 1;
                    while(level < target_level){
                        level++;
                        level_up_timer = 2.0f;
                        int added = spawn_safe_obstacle(map, width, height, snake_row, snake_col, *snake_len);
                        if(added){
                            sprintf(status, "LEVEL UP! (LV %d - Speed UP & +1 Obstacle)", level);
                        }else{
                            sprintf(status, "LEVEL UP! (LV %d - Speed UP!)", level);
                        }
                    }

                    if(check_collision(map, snake_row, snake_col, *snake_len)){
                        if(lives > 1){
                            lives--;
                            strcpy(status, "Extra Life used! Restart at center.");
                            record_snake(snake_row, snake_col, snake_len, move, width, height);
                            queue_count = 0;
                            is_started = 0;
                            move_timer = 0.0f;
                            for(int i = 0; i < *snake_len; i++){
                                if(map[snake_row[i]][snake_col[i]] == OBSTACLE){
                                    map[snake_row[i]][snake_col[i]] = EMPTY;
                                }
                            }
                        }else{
                            game_state = 1;
                        }
                    }else if(*snake_len >= target_len){
                        game_state = 2;
                    }
                }
            }
        }else{
            if(IsKeyPressed(KEY_R)){
                replay = 1;
                break;
            }
        }

        int display_dir = (queue_count > 0) ? dir_queue[0] : *move;

        BeginDrawing();
        ClearBackground((Color){22, 26, 34, 255});

        draw_map(map, width, height, snake_row, snake_col, *snake_len,
                display_dir, *score, target_len, lives, speed_up, status,
                one_block_size, offset_x, hud_height,
                combo, combo_timer, poison_timer, golden_timer, level, level_up_timer);

        if(game_state != 0){
            DrawRectangle(0, win_h / 2 - 55, win_w, 110, (Color){0, 0, 0, 200});
            if(game_state == 1){
                DrawText("GAME OVER!", win_w / 2 - 90, win_h / 2 - 38, 28, RED);
            }else{
                DrawText("YOU WIN!", win_w / 2 - 70, win_h / 2 - 38, 28, GOLD);
            }
            DrawText("Press [R] to Play Again  |  [ESC] to Quit", win_w / 2 - 175, win_h / 2 + 8, 18, RAYWHITE);
        }else if(!IsWindowFocused()){
            DrawRectangle(0, win_h / 2 - 25, win_w, 50, (Color){0, 0, 0, 180});
            DrawText("Click inside this window to control!", win_w / 2 - 165, win_h / 2 - 10, 18, YELLOW);
        }else if(!is_started){
            DrawRectangle(0, win_h / 2 - 25, win_w, 50, (Color){0, 0, 0, 160});
            DrawText("Press W / A / S / D to Start!", win_w / 2 - 145, win_h / 2 - 10, 20, GREEN);
        }

        EndDrawing();
    }

    CloseWindow();
    return replay;
}

int spawn_safe_obstacle(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len){
    int empty_count = 0;
    for(int r = 1; r < height - 1; r++){
        for(int c = 1; c < width - 1; c++){
            if(map[r][c] == EMPTY && !snake_location(snake_row, snake_col, snake_len, r, c)){
                empty_count++;
            }
        }
    }
    if(empty_count <= snake_len + 6){
        return 0;
    }

    int row, col;
    int tries = 0;
    while(tries < (width * height * 2)){
        tries++;
        row = rand() % (height - 2) + 1;
        col = rand() % (width - 2) + 1;

        if(map[row][col] != EMPTY || snake_location(snake_row, snake_col, snake_len, row, col))
            continue;

        if(abs(row - snake_row[0]) + abs(col - snake_col[0]) <= 3)
            continue;

        map[row][col] = OBSTACLE;
        int traps_item = 0;
        for(int r = 1; r < height - 1 && !traps_item; r++){
            for(int c = 1; c < width - 1; c++){
                int cell = map[r][c];
                if(cell == FOOD || cell == BOOSTER || cell == GOLDEN_APPLE){
                    if(is_trapped(map, width, height, r, c)){
                        traps_item = 1;
                        break;
                    }
                }
            }
        }

        if(traps_item){
            map[row][col] = EMPTY;
            continue;
        }

        return 1;
    }
    return 0;
}

void spawn_portals(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len){
    int ar = -1, ac = -1;
    int tries = 0;

    while(tries < width * height * 2){
        tries++;
        int r = rand() % (height - 2) + 1;
        int c = rand() % (width - 2) + 1;
        if(map[r][c] != EMPTY || snake_location(snake_row, snake_col, snake_len, r, c))
            continue;
        if(r == snake_row[0] && c > snake_col[0] && c <= snake_col[0] + 2)
            continue;
        if(count_block(map, r, c) >= 3)
            continue;
        ar = r;
        ac = c;
        break;
    }
    if(ar == -1) return;

    tries = 0;
    while(tries < width * height * 2){
        tries++;
        int r = rand() % (height - 2) + 1;
        int c = rand() % (width - 2) + 1;
        if(map[r][c] != EMPTY || snake_location(snake_row, snake_col, snake_len, r, c))
            continue;
        if(r == snake_row[0] && c > snake_col[0] && c <= snake_col[0] + 2)
            continue;
        if(count_block(map, r, c) >= 3)
            continue;
        if(abs(r - ar) + abs(c - ac) < 3)
            continue;

        map[ar][ac] = PORTAL_ENTER;
        map[r][c] = PORTAL_EXIT;
        return;
    }
}