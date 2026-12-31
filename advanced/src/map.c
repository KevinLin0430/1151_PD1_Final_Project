#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "map.h"
#include "snake.h"
#include "raylib.h"
#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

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

static int draw_button(Rectangle rect, const char *text, int font_size, Color base_col, Color hover_col){
    Vector2 mouse = GetMousePosition();
    int hovered = CheckCollisionPointRec(mouse, rect);
    DrawRectangleRounded(rect, 0.25f, 8, hovered ? hover_col : base_col);
    DrawRectangleLinesEx(rect, 2.0f, hovered ? RAYWHITE : (Color){120, 140, 165, 255});

    int text_w = MeasureText(text, font_size);
    DrawText(text,
             (int)(rect.x + (rect.width - text_w) / 2),
             (int)(rect.y + (rect.height - font_size) / 2),
             font_size, RAYWHITE);

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void get_skin_colors(int skin_id, Color *body_color, Color *head_color){
    if(skin_id == 1){
        *body_color = (Color){40, 150, 235, 255};
        *head_color = (Color){120, 230, 255, 255};
    }else if(skin_id == 2){
        *body_color = ORANGE;
        *head_color = GOLD;
    }else{
        *body_color = GREEN;
        *head_color = LIME;
    }
}

static void draw_snake_accessory(int head_x, int head_y, int one_block_size, int display_dir, int hat_id){
    float s = (float)one_block_size;

    if(hat_id == 1){
        /* Crown on top of head */
        DrawRectangle((int)(head_x + s * 0.2f), (int)(head_y - s * 0.08f),
                      (int)(s * 0.6f), (int)(s * 0.18f), GOLD);
        DrawTriangle((Vector2){head_x + s * 0.28f, head_y - s * 0.30f},
                     (Vector2){head_x + s * 0.20f, head_y - s * 0.06f},
                     (Vector2){head_x + s * 0.38f, head_y - s * 0.06f}, YELLOW);
        DrawTriangle((Vector2){head_x + s * 0.50f, head_y - s * 0.36f},
                     (Vector2){head_x + s * 0.36f, head_y - s * 0.06f},
                     (Vector2){head_x + s * 0.64f, head_y - s * 0.06f}, GOLD);
        DrawTriangle((Vector2){head_x + s * 0.72f, head_y - s * 0.30f},
                     (Vector2){head_x + s * 0.62f, head_y - s * 0.06f},
                     (Vector2){head_x + s * 0.80f, head_y - s * 0.06f}, YELLOW);
    }else if(hat_id == 2){
        /* Sunglasses aligned with facing direction */
        if(display_dir == MOVE_UP || display_dir == MOVE_DOWN){
            int gy = (display_dir == MOVE_UP) ? (int)(head_y + s * 0.19f) : (int)(head_y + s * 0.63f);
            DrawRectangle((int)(head_x + s * 0.14f), gy, (int)(s * 0.30f), (int)(s * 0.18f), BLACK);
            DrawRectangle((int)(head_x + s * 0.56f), gy, (int)(s * 0.30f), (int)(s * 0.18f), BLACK);
            DrawRectangle((int)(head_x + s * 0.44f), gy + (int)(s * 0.06f), (int)(s * 0.12f), (int)(s * 0.05f), DARKGRAY);
            DrawRectangle((int)(head_x + s * 0.18f), gy + 2, (int)(s * 0.08f), (int)(s * 0.04f), RAYWHITE);
            DrawRectangle((int)(head_x + s * 0.60f), gy + 2, (int)(s * 0.08f), (int)(s * 0.04f), RAYWHITE);
        }else{
            int gx = (display_dir == MOVE_LEFT) ? (int)(head_x + s * 0.19f) : (int)(head_x + s * 0.63f);
            DrawRectangle(gx, (int)(head_y + s * 0.14f), (int)(s * 0.18f), (int)(s * 0.30f), BLACK);
            DrawRectangle(gx, (int)(head_y + s * 0.56f), (int)(s * 0.18f), (int)(s * 0.30f), BLACK);
            DrawRectangle(gx + (int)(s * 0.06f), (int)(head_y + s * 0.44f), (int)(s * 0.05f), (int)(s * 0.12f), DARKGRAY);
            DrawRectangle(gx + 2, (int)(head_y + s * 0.18f), (int)(s * 0.04f), (int)(s * 0.08f), RAYWHITE);
            DrawRectangle(gx + 2, (int)(head_y + s * 0.60f), (int)(s * 0.04f), (int)(s * 0.08f), RAYWHITE);
        }
    }else if(hat_id == 3){
        /* Bow tie near bottom edge */
        float bx = head_x + s * 0.50f;
        float by = head_y + s * 0.90f;
        DrawTriangle((Vector2){bx, by},
                     (Vector2){bx - s * 0.24f, by - s * 0.12f},
                     (Vector2){bx - s * 0.24f, by + s * 0.12f}, RED);
        DrawTriangle((Vector2){bx, by},
                     (Vector2){bx + s * 0.24f, by + s * 0.12f},
                     (Vector2){bx + s * 0.24f, by - s * 0.12f}, RED);
        DrawCircle((int)bx, (int)by, s * 0.07f, MAROON);
    }
}

static void draw_map(int **map, int width, int height, int *snake_row, int *snake_col, int snake_len,
                            int display_dir, int score, int high_score, int target_len, int lives, float speed_up,
                            const char *status, int one_block_size, int offset_x, int head_display,
                            int combo, float combo_timer, float poison_timer, float golden_timer, 
                            int level, float level_up_timer, int skin_id, int hat_id, int win_w){
    Color lv_color = (level_up_timer > 0.0f) ? GOLD : SKYBLUE;
    DrawText(TextFormat("LV %d", level), 16, 10, 18, lv_color);
    const char *hud_text = TextFormat("| Score: %d | Best: %d | Len: %d/%d | Lives:", score, high_score, snake_len, target_len);
    DrawText(hud_text, 74, 12, 15, RAYWHITE);

    int dot_start_x = 74 + MeasureText(hud_text, 15) + 12;
    int max_dots = (lives > 6) ? 6 : lives;
    for(int i = 0; i < max_dots; i++){
        DrawCircle(dot_start_x + i * 16, 19, 5.5f, RED);
    }
    if(lives > 6){
        DrawText(TextFormat("+%d", lives - 6), dot_start_x + max_dots * 16, 12, 14, RED);
    }

    DrawText(TextFormat("Status: %s", status), 16, 38, 14, (speed_up > 0.0f) ? SKYBLUE : LIGHTGRAY);

    int bar_x = win_w - 150;
    if(combo > 0 && combo_timer > 0.0f){
        Color combo_col = (combo >= 3) ? GOLD : ORANGE;
        DrawText(TextFormat("COMBO x%d", combo), bar_x, 8, 16, combo_col);
        DrawRectangleLines(bar_x, 28, 125, 12, combo_col);
        int bar_w = (int)(121.0f * (combo_timer / COMBO_TIME));
        if(bar_w < 0) bar_w = 0;
        if(bar_w > 121) bar_w = 121;
        DrawRectangle(bar_x + 2, 30, bar_w, 8, combo_col);
    }else{
        DrawText("COMBO x1", bar_x, 8, 16, GRAY);
        DrawRectangleLines(bar_x, 28, 125, 12, DARKGRAY);
    }

    if(speed_up > 0.0f){
        float ratio = speed_up / SPEED_BOOST_TIME;
        if(ratio > 1.0f) ratio = 1.0f;
        DrawText(TextFormat("SPEED %.1fs", speed_up), bar_x, 45, 12, SKYBLUE);
        DrawRectangleLines(bar_x, 59, 125, 10, SKYBLUE);
        DrawRectangle(bar_x + 2, 61, (int)(121.0f * ratio), 6, SKYBLUE);
    }else{
        DrawText("SPEED NORMAL", bar_x, 45, 12, GRAY);
        DrawRectangleLines(bar_x, 59, 125, 10, DARKGRAY);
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
                    int q_size = (one_block_size >= 32) ? 16 : 12;
                    int q_w = MeasureText("?", q_size);
                    DrawText("?", x + (one_block_size - q_w) / 2, y + (one_block_size - q_size) / 2, q_size, BLACK);
                }else if(map[r][c] == POISON_APPLE){
                    if(poison_timer > 2.5f || ((int)(poison_timer * 8.0f) % 2 == 0)){
                        DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.35f, PURPLE);
                        int ex_w = MeasureText("!", 14);
                        DrawText("!", x + (one_block_size - ex_w) / 2, y + (one_block_size - 14) / 2, 14, WHITE);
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
                    const char *tag = (map[r][c] == PORTAL_ENTER) ? "A" : "B";
                    int tag_size = (one_block_size >= 32) ? 14 : 11;
                    int text_w = MeasureText(tag, tag_size);
                    DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * pulse, outer);
                    DrawCircle(x + one_block_size / 2, y + one_block_size / 2, one_block_size * 0.22f, inner);
                    DrawText(tag, x + (one_block_size - text_w) / 2, y + (one_block_size - tag_size) / 2, tag_size, RAYWHITE);
                }
            }
        }
    }

    Color body_color, head_color;
    get_skin_colors(skin_id, &body_color, &head_color);
    if(speed_up > 0.0f){
        body_color = SKYBLUE;
        head_color = YELLOW;
    }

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

    draw_snake_accessory(head_x, head_y, one_block_size, display_dir, hat_id);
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

int play_continue(int **map, int width, int height, int *snake_row, int *snake_col, int *snake_len,int *move, int *score, int target_len,
                  int *inner_w, int *inner_h, int *skin_id, int *hat_id,float *volume, int *muted, int *high_score, int *screen_mode){

    int lives = 1;
    int level = 1;
    float level_up_timer = 0.0f;
    float speed_up = 0.0f;
    char status[64] = "None";
    int dir_queue[2];
    int queue_count = 0;
    float move_timer = 0.0f;
    int is_started = 0;
    int game_state = 0;
    int action = 0;
    int old_w = *inner_w;
    int old_h = *inner_h;
    int new_record = 0;
    int record_saved = 0;
    int combo = 0;
    float combo_timer = 0.0f;
    int poison_row = -1, poison_col = -1;
    float poison_timer = 0.0f;
    int golden_row = -1, golden_col = -1;
    float golden_timer = 0.0f;
    float special_apple_duration = 4.0f;

    const char *skin_names[3] = {"Classic Green", "Cyber Blue", "Flame Orange"};
    const char *hat_names[4] = {"None", "Crown", "Sunglasses", "Bow Tie"};

    char effect_text[32] = "";
    float effect_x = 0.0f, effect_y = 0.0f, effect_timer = 0.0f;
    Color effect_color = GOLD;
    float flash_timer = 0.0f;
    Color flash_color = GOLD;
    float shake_timer = 0.0f;
    float ring_x = 0.0f, ring_y = 0.0f, ring_timer = 0.0f;
    Color ring_color = SKYBLUE;

    spawn_portals(map, width, height, snake_row, snake_col, *snake_len);

    while(!WindowShouldClose()){
        float dt = GetFrameTime();
        if(IsKeyPressed(KEY_F11))ToggleFullscreen();

        int cur_w = GetScreenWidth();
        int cur_h = GetScreenHeight();
        int hud_height = 82;
        int bottom_hint_h = 38;
        int pad_x = 28;

        int max_cell_w = (cur_w - pad_x * 2) / width;
        int max_cell_h = (cur_h - hud_height - bottom_hint_h - 12) / height;
        int one_block_size = (max_cell_w < max_cell_h) ? max_cell_w : max_cell_h;
        if(one_block_size < 16) one_block_size = 16;

        int board_w = width * one_block_size;
        int board_h = height * one_block_size;
        int offset_x = (cur_w - board_w) / 2;
        int offset_y = hud_height + ((cur_h - hud_height - bottom_hint_h) - board_h) / 2;

        float base_interval = 0.26f - (level - 1) * 0.02f;
        if(base_interval < 0.12f){
            base_interval = 0.12f;
        }
        float step_interval = (speed_up > 0.0f) ? (base_interval * 0.55f) : base_interval;
        if(step_interval < 0.075f){
            step_interval = 0.075f;
        }

        if(*screen_mode == SCREEN_PLAYING){
            /* Visual FX timers tick even during respawn pause */
            if(effect_timer > 0.0f){
                effect_timer -= dt;
                effect_y -= 45.0f * dt;
                if(effect_timer < 0.0f) effect_timer = 0.0f;
            }
            if(flash_timer > 0.0f){
                flash_timer -= dt;
                if(flash_timer < 0.0f) flash_timer = 0.0f;
            }
            if(shake_timer > 0.0f){
                shake_timer -= dt;
                if(shake_timer < 0.0f) shake_timer = 0.0f;
            }
            if(ring_timer > 0.0f){
                ring_timer -= dt;
                if(ring_timer < 0.0f) ring_timer = 0.0f;
            }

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
                    if(speed_up > 0.0f){
                        speed_up -= dt;
                        if(speed_up < 0.0f) speed_up = 0.0f;
                    }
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
                                    strcpy(status, "Golden Apple appeared!");
                                    spawned = 1;
                                }
                            }else{
                                if(random_generate_item_time(map, width, height, snake_row, snake_col, *snake_len, POISON_APPLE, &poison_row, &poison_col)){
                                    poison_timer = 8.0f;
                                    strcpy(status, "Poison Apple appeared!");
                                    spawned = 1;
                                }
                            }

                            special_apple_duration = spawned ? 4.5f : 2.0f;
                        }
                    }

                    move_timer += dt;

                    if(move_timer >= step_interval){
                        move_timer = 0.0f;
                        if(queue_count > 0){
                            *move = dir_queue[0];
                            dir_queue[0] = dir_queue[1];
                            queue_count--;
                        }

                        /* Snapshot before move to detect special events for visual FX */
                        int prev_r = snake_row[0], prev_c = snake_col[0];
                        int prev_score = *score, prev_lives = lives, prev_len = *snake_len;
                        float prev_speed = speed_up, prev_poison = poison_timer, prev_golden = golden_timer;

                        int pre_move = *move;
                        move_snake(map, width, height, snake_row, snake_col, snake_len, move,
                                   score, &lives, &speed_up, status,
                                   &combo, &combo_timer, &poison_timer, &golden_timer);
                        if(*move != pre_move){
                            queue_count = 0;
                        }

                        if(*score > *high_score){
                            *high_score = *score;
                            new_record = 1;
                        }

                        float head_cx = (float)(offset_x + snake_col[0] * one_block_size + one_block_size / 2);
                        float head_cy = (float)(offset_y + snake_row[0] * one_block_size + one_block_size / 2);

                        if(abs(snake_row[0] - prev_r) + abs(snake_col[0] - prev_c) > 1){
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.45f; ring_color = SKYBLUE;
                            strcpy(effect_text, "WARP!");
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 0.8f; effect_color = SKYBLUE;
                        }

                        if(speed_up > prev_speed){
                            strcpy(effect_text, "SPEED UP!");
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 1.0f; effect_color = SKYBLUE;
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.45f; ring_color = SKYBLUE;
                            flash_timer = 0.25f; flash_color = SKYBLUE;
                        }else if(lives > prev_lives){
                            strcpy(effect_text, "+1 LIFE!");
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 1.0f; effect_color = LIME;
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.45f; ring_color = LIME;
                            flash_timer = 0.28f; flash_color = GOLD;
                        }else if(prev_golden > 0.0f && golden_timer == 0.0f){
                            snprintf(effect_text, sizeof(effect_text), "+%d!", *score - prev_score);
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 1.1f; effect_color = GOLD;
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.5f; ring_color = GOLD;
                            flash_timer = 0.28f; flash_color = GOLD;
                        }else if(prev_poison > 0.0f && poison_timer == 0.0f){
                            if(*score < prev_score){
                                snprintf(effect_text, sizeof(effect_text), "POISON %d!", *score - prev_score);
                            }else{
                                strcpy(effect_text, "POISON!");
                            }
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 1.1f; effect_color = PURPLE;
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.5f; ring_color = PURPLE;
                            flash_timer = 0.28f; flash_color = PURPLE;
                            shake_timer = 0.25f;
                        }else if(*snake_len < prev_len || (*score - prev_score == 20 && *snake_len == prev_len)){
                            strcpy(effect_text, "SHRINK!");
                            effect_x = head_cx; effect_y = head_cy - 10; effect_timer = 1.0f; effect_color = ORANGE;
                            ring_x = head_cx; ring_y = head_cy; ring_timer = 0.45f; ring_color = ORANGE;
                        }

                        int target_level = (*score / LEVEL_UP_SCORE) + 1;
                        while(level < target_level){
                            level++;
                            level_up_timer = 2.0f;
                            int added = spawn_safe_obstacle(map, width, height, snake_row, snake_col, *snake_len);
                            if(added){
                                snprintf(status, sizeof(status), "LV %d! Speed UP & +1 Wall", level);
                            }else{
                                snprintf(status, sizeof(status), "LV %d! Speed UP!", level);
                            }
                            flash_timer = 0.25f; flash_color = GOLD;
                        }

                        if(check_collision(map, snake_row, snake_col, *snake_len)){
                            if(lives > 1){
                                lives--;
                                strcpy(status, "Extra Life used! Restart.");
                                record_snake(snake_row, snake_col, snake_len, move, width, height);
                                queue_count = 0;
                                is_started = 0;
                                move_timer = 0.0f;
                                flash_timer = 0.30f; flash_color = GOLD;
                                shake_timer = 0.22f;
                                for(int i = 0; i < *snake_len; i++){
                                    if(map[snake_row[i]][snake_col[i]] == OBSTACLE){
                                        map[snake_row[i]][snake_col[i]] = EMPTY;
                                    }
                                }
                            }else{
                                game_state = 1;
                                if(new_record && !record_saved){
                                    save_high_score(*high_score);
                                    record_saved = 1;
                                }
                            }
                        }else if(*snake_len >= target_len){
                            game_state = 2;
                            if(new_record && !record_saved){
                                save_high_score(*high_score);
                                record_saved = 1;
                            }
                        }
                    }
                }
            }else{
                if(IsKeyPressed(KEY_R)){
                    *screen_mode = SCREEN_PLAYING;
                    action = 1;
                }else if(IsKeyPressed(KEY_T)){
                    *screen_mode = SCREEN_TITLE;
                    action = 1;
                }
            }
        }

        int display_dir = (queue_count > 0) ? dir_queue[0] : *move;
        int cx = cur_w / 2;
        int cy = cur_h / 2;

        BeginDrawing();
        ClearBackground((Color){22, 26, 34, 255});

        if(*screen_mode == SCREEN_TITLE){
            const char *title = "SNAKE GAME";
            DrawText(title, cx - MeasureText(title, 54) / 2, cy - 195, 54, LIME);
            const char *sub = "PD1 Final Project - Advanced Edition";
            DrawText(sub, cx - MeasureText(sub, 18) / 2, cy - 132, 18, LIGHTGRAY);
            const char *meta = TextFormat("BEST: %d   |   MAP: %d x %d", *high_score, *inner_w, *inner_h);
            DrawText(meta, cx - MeasureText(meta, 18) / 2, cy - 96, 18, (*high_score > 0) ? GOLD : SKYBLUE);

            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy - 55), 240, 50}, "START", 22, (Color){38, 130, 72, 255}, (Color){52, 168, 92, 255})){
                *screen_mode = SCREEN_PLAYING;
                if(*inner_w != old_w || *inner_h != old_h){
                    action = 1;
                }
            }
            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 10), 240, 50}, "SETTINGS", 20, (Color){45, 70, 100, 255}, (Color){65, 98, 138, 255})){
                *screen_mode = SCREEN_SETTINGS;
            }
            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 75), 240, 50}, "SKINS", 20, (Color){45, 70, 100, 255}, (Color){65, 98, 138, 255})){
                *screen_mode = SCREEN_SKINS;
            }
            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 140), 240, 50}, "HOW TO PLAY", 20, (Color){45, 70, 100, 255}, (Color){65, 98, 138, 255})){
                *screen_mode = SCREEN_HOWTO;
            }
        }else if(*screen_mode == SCREEN_SETTINGS){
            const char *h = "SETTINGS";
            DrawText(h, cx - MeasureText(h, 38) / 2, cy - 220, 38, SKYBLUE);

            const char *vol_lbl = TextFormat("VOLUME: %d%%", (*muted) ? 0 : (int)((*volume) * 100.0f + 0.5f));
            DrawText(vol_lbl, cx - MeasureText(vol_lbl, 18) / 2, cy - 150, 18, RAYWHITE);

            if(draw_button((Rectangle){(float)(cx - 135), (float)(cy - 118), 48, 40}, "-", 24, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *volume -= 0.1f;
                if(*volume < 0.0f) *volume = 0.0f;
                *muted = 0;
                if(IsAudioDeviceReady()) SetMasterVolume(*volume);
            }
            DrawRectangle(cx - 75, cy - 105, 150, 14, DARKGRAY);
            DrawRectangle(cx - 75, cy - 105, (int)(150.0f * ((*muted) ? 0.0f : (*volume))), 14, SKYBLUE);
            DrawRectangleLines(cx - 75, cy - 105, 150, 14, RAYWHITE);
            if(draw_button((Rectangle){(float)(cx + 87), (float)(cy - 118), 48, 40}, "+", 24, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *volume += 0.1f;
                if(*volume > 1.0f) *volume = 1.0f;
                *muted = 0;
                if(IsAudioDeviceReady()) SetMasterVolume(*volume);
            }

            if(draw_button((Rectangle){(float)(cx - 150), (float)(cy - 60), 300, 42}, (*muted) ? "AUDIO: MUTED" : "AUDIO: ON", 18,
                           (*muted) ? (Color){135, 50, 50, 255} : (Color){45, 70, 100, 255},
                           (*muted) ? (Color){170, 68, 68, 255} : (Color){65, 98, 138, 255})){
                *muted = !(*muted);
                if(IsAudioDeviceReady()) SetMasterVolume((*muted) ? 0.0f : (*volume));
            }

            const char *disp_txt = IsWindowFullscreen() ? "DISPLAY: FULLSCREEN" : "DISPLAY: WINDOWED";
            if(draw_button((Rectangle){(float)(cx - 150), (float)(cy - 6), 300, 42}, disp_txt, 18, (Color){45, 70, 100, 255}, (Color){65, 98, 138, 255})){
                ToggleFullscreen();
            }

            if(draw_button((Rectangle){(float)(cx - 150), (float)(cy + 58), 48, 42}, "-", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                if(*inner_w > 5) (*inner_w)--;
            }
            const char *w_lbl = TextFormat("MAP WIDTH: %d", *inner_w);
            DrawText(w_lbl, cx - MeasureText(w_lbl, 18) / 2, cy + 70, 18, RAYWHITE);
            if(draw_button((Rectangle){(float)(cx + 102), (float)(cy + 58), 48, 42}, "+", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                if(*inner_w < 24) (*inner_w)++;
            }

            if(draw_button((Rectangle){(float)(cx - 150), (float)(cy + 112), 48, 42}, "-", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                if(*inner_h > 5) (*inner_h)--;
            }
            const char *h_lbl = TextFormat("MAP HEIGHT: %d", *inner_h);
            DrawText(h_lbl, cx - MeasureText(h_lbl, 18) / 2, cy + 124, 18, RAYWHITE);
            if(draw_button((Rectangle){(float)(cx + 102), (float)(cy + 112), 48, 42}, "+", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                if(*inner_h < 20) (*inner_h)++;
            }

            const char *size_hint = "Map size applies when you press START";
            DrawText(size_hint, cx - MeasureText(size_hint, 14) / 2, cy + 164, 14, GRAY);

            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 190), 240, 48}, "BACK", 20, (Color){70, 78, 92, 255}, (Color){98, 110, 128, 255})){
                *screen_mode = SCREEN_TITLE;
            }
        }else if(*screen_mode == SCREEN_SKINS){
            const char *h = "SKINS & ACCESSORIES";
            DrawText(h, cx - MeasureText(h, 34) / 2, cy - 185, 34, GOLD);

            /* Live preview snake */
            int p_size = 44;
            int p_y = cy - 95;
            Color p_body, p_head;
            get_skin_colors(*skin_id, &p_body, &p_head);
            for(int i = 3; i >= 1; i--){
                int px = cx - (2 * p_size) + (3 - i) * p_size;
                DrawRectangle(px + 2, p_y + 2, p_size - 4, p_size - 4, p_body);
            }
            int p_head_x = cx - (2 * p_size) + 3 * p_size;
            DrawRectangle(p_head_x + 2, p_y + 2, p_size - 4, p_size - 4, p_head);
            DrawCircle((int)(p_head_x + p_size * 0.72f), (int)(p_y + p_size * 0.28f), p_size * 0.11f, BLACK);
            DrawCircle((int)(p_head_x + p_size * 0.72f), (int)(p_y + p_size * 0.72f), p_size * 0.11f, BLACK);
            draw_snake_accessory(p_head_x, p_y, p_size, MOVE_RIGHT, *hat_id);

            if(draw_button((Rectangle){(float)(cx - 165), (float)(cy + 10), 48, 42}, "<", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *skin_id = (*skin_id + 2) % 3;
            }
            const char *s_lbl = TextFormat("Skin: %s", skin_names[*skin_id]);
            DrawText(s_lbl, cx - MeasureText(s_lbl, 19) / 2, cy + 21, 19, RAYWHITE);
            if(draw_button((Rectangle){(float)(cx + 117), (float)(cy + 10), 48, 42}, ">", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *skin_id = (*skin_id + 1) % 3;
            }

            if(draw_button((Rectangle){(float)(cx - 165), (float)(cy + 72), 48, 42}, "<", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *hat_id = (*hat_id + 3) % 4;
            }
            const char *h_lbl = TextFormat("Hat: %s", hat_names[*hat_id]);
            DrawText(h_lbl, cx - MeasureText(h_lbl, 19) / 2, cy + 83, 19, RAYWHITE);
            if(draw_button((Rectangle){(float)(cx + 117), (float)(cy + 72), 48, 42}, ">", 22, (Color){45, 70, 100, 255}, (Color){70, 105, 145, 255})){
                *hat_id = (*hat_id + 1) % 4;
            }

            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 148), 240, 48}, "BACK", 20, (Color){70, 78, 92, 255}, (Color){98, 110, 128, 255})){
                *screen_mode = SCREEN_TITLE;
            }
        }else if(*screen_mode == SCREEN_HOWTO){
            const char *h = "HOW TO PLAY";
            DrawText(h, cx - MeasureText(h, 36) / 2, cy - 205, 36, LIME);

            int ix = cx - 210;
            int tx = cx - 170;
            int y0 = cy - 125;
            DrawCircle(ix, y0, 12, RED);
            DrawText("Food: +10 x Combo, grow +1", tx, y0 - 9, 18, RAYWHITE);

            DrawCircle(ix, y0 + 42, 13, GOLD);
            DrawCircle(ix - 3, y0 + 39, 3, RAYWHITE);
            DrawText("Golden Apple: +50 x Combo (timed)", tx, y0 + 33, 18, RAYWHITE);

            DrawCircle(ix, y0 + 84, 12, PURPLE);
            DrawText("!", ix - 2, y0 + 77, 14, WHITE);
            DrawText("Poison Apple: -15 pts, shrink (timed)", tx, y0 + 75, 18, RAYWHITE);

            DrawRectangle(ix - 11, y0 + 115, 22, 22, GOLD);
            DrawText("?", ix - 4, y0 + 118, 15, BLACK);
            DrawText("Booster: Speed UP / Shrink / +1 Life", tx, y0 + 117, 18, RAYWHITE);

            DrawCircle(ix - 10, y0 + 168, 10, SKYBLUE);
            DrawCircle(ix + 10, y0 + 168, 10, ORANGE);
            DrawText("Portals A/B: Warp across the map", tx, y0 + 159, 18, RAYWHITE);

            DrawRectangle(ix - 11, y0 + 199, 22, 22, (Color){190, 95, 45, 255});
            DrawText("Obstacle: Avoid walls & orange blocks", tx, y0 + 201, 18, RAYWHITE);

            const char *ctrl = "Move: WASD / Arrows  |  Fullscreen: F11  |  Replay: R  |  Title: T";
            DrawText(ctrl, cx - MeasureText(ctrl, 16) / 2, cy + 122, 16, SKYBLUE);

            if(draw_button((Rectangle){(float)(cx - 120), (float)(cy + 160), 240, 48}, "BACK", 20, (Color){70, 78, 92, 255}, (Color){98, 110, 128, 255})){
                *screen_mode = SCREEN_TITLE;
            }
        }else{
            int shake_x = (shake_timer > 0.0f) ? (rand() % 9 - 4) : 0;
            int shake_y = (shake_timer > 0.0f) ? (rand() % 9 - 4) : 0;

            draw_map(map, width, height, snake_row, snake_col, *snake_len,
                     display_dir, *score, *high_score, target_len, lives, speed_up, status,
                     one_block_size, offset_x + shake_x, offset_y + shake_y,
                     combo, combo_timer, poison_timer, golden_timer,
                     level, level_up_timer, *skin_id, *hat_id, cur_w);

            if(ring_timer > 0.0f){
                float p = 1.0f - (ring_timer / 0.45f);
                float rad = one_block_size * (0.3f + 1.5f * p);
                DrawCircleLines((int)ring_x, (int)ring_y, rad, Fade(ring_color, ring_timer / 0.45f));
            }
            if(effect_timer > 0.0f){
                int fw = MeasureText(effect_text, 20);
                DrawText(effect_text, (int)(effect_x - fw / 2), (int)effect_y, 20, Fade(effect_color, effect_timer));
            }
            if(flash_timer > 0.0f){
                DrawRectangle(0, 0, cur_w, cur_h, Fade(flash_color, 0.22f * (flash_timer / 0.30f)));
            }
            if(speed_up > 0.0f){
                DrawRectangleLinesEx((Rectangle){0, 0, (float)cur_w, (float)cur_h}, 5.0f, Fade(SKYBLUE, 0.65f));
            }

            if(game_state != 0){
                int box_h = new_record ? 148 : 124;
                int box_y = cy - box_h / 2;
                DrawRectangle(0, box_y, cur_w, box_h, (Color){0, 0, 0, 205});
                const char *end_msg = (game_state == 1) ? "GAME OVER!" : "YOU WIN!";
                Color end_col = (game_state == 1) ? RED : GOLD;
                DrawText(end_msg, cx - MeasureText(end_msg, 30) / 2, box_y + 16, 30, end_col);
                int next_y = box_y + 52;
                if(new_record){
                    const char *rec_msg = TextFormat("NEW HIGH SCORE: %d!", *high_score);
                    DrawText(rec_msg, cx - MeasureText(rec_msg, 20) / 2, next_y, 20, GOLD);
                    next_y += 28;
                }
                const char *sub_msg = "Press [R] to Play Again  |  [T] Title  |  [ESC] Quit";
                DrawText(sub_msg, cx - MeasureText(sub_msg, 17) / 2, next_y + 4, 17, RAYWHITE);
            }else if(!IsWindowFocused()){
                DrawRectangle(0, cur_h / 2 - 25, cur_w, 50, (Color){0, 0, 0, 180});
                const char *foc_msg = "Click inside this window to control!";
                DrawText(foc_msg, cx - MeasureText(foc_msg, 18) / 2, cur_h / 2 - 10, 18, YELLOW);
            }else if(!is_started){
                const char *hint = "Press W / A / S / D to Start!";
                int hint_w = MeasureText(hint, 16);
                float alpha = 0.65f + 0.35f * (float)sin(GetTime() * 4.0);
                DrawText(hint, cx - hint_w / 2, cur_h - 28, 16, Fade(LIME, alpha));
            }
        }

        EndDrawing();

        if(action != 0){
            break;
        }
    }

    if(new_record && !record_saved){
        save_high_score(*high_score);
    }
    return action;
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
                }else if(cell == PORTAL_ENTER || cell == PORTAL_EXIT){
                    if(count_block(map, r, c) >= 3){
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

int load_high_score(void){
#if defined(PLATFORM_WEB)
    return EM_ASM_INT({
        var val = window.localStorage.getItem('snake_pd1_highscore');
        return val ? parseInt(val, 10) || 0 : 0;
    });
#else
    FILE *fp = fopen("highscore.txt", "r");
    if(fp == NULL) return 0;
    int hs = 0;
    if(fscanf(fp, "%d", &hs) != 1 || hs < 0){
        hs = 0;
    }
    fclose(fp);
    return hs;
#endif
}

void save_high_score(int score){
#if defined(PLATFORM_WEB)
    EM_ASM({
        window.localStorage.setItem('snake_pd1_highscore', String($0));
    }, score);
#else
    FILE *fp = fopen("highscore.txt", "w");
    if(fp == NULL) return;
    fprintf(fp, "%d\n", score);
    fclose(fp);
#endif
}