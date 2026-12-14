#include "snake_ai.h"
#include "snake_core.h"

#include <stdio.h>
#include <string.h>

static int read_initial_map(char rows[SNAKE_ROWS][SNAKE_COLS + 1])
{
    char line[128];
    int row;

    for (row = 0; row < SNAKE_ROWS; ++row) {
        size_t length;
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }
        length = strcspn(line, "\r\n");
        line[length] = '\0';
        if (length != SNAKE_COLS) {
            fprintf(stderr, "第 %d 行地图长度不是 20。\n", row);
            return 0;
        }
        memcpy(rows[row], line, SNAKE_COLS + 1);
    }
    return 1;
}

static void print_final_state(const SnakeGame *game)
{
    char rows[SNAKE_ROWS][SNAKE_COLS + 1];
    int row;

    snake_render(game, rows);
    for (row = 0; row < SNAKE_ROWS; ++row) {
        printf("%s\n", rows[row]);
    }
    printf("%d\n", game->score);
    fflush(stdout);
}

int main(void)
{
    char rows[SNAKE_ROWS][SNAKE_COLS + 1];
    char error[160];
    SnakeGame game;
    int growth_interval;

    if (!read_initial_map(rows)) {
        fprintf(stderr, "无法读取 20 行初始地图。\n");
        return 1;
    }
    if (scanf("%d", &growth_interval) != 1) {
        fprintf(stderr, "无法读取增长周期 N。\n");
        return 1;
    }
    if (!snake_init_from_rows(&game, rows, growth_interval, error, sizeof(error))) {
        fprintf(stderr, "初始地图无效：%s\n", error);
        return 1;
    }

    for (;;) {
        SnakeDirection direction = snake_ai_choose(&game);
        SnakeGame before_move = game;
        SnakeStepResult prediction;
        int response_row;
        int response_col;

        printf("%c\n%d\n", snake_direction_char(direction), before_move.score);
        fflush(stdout);

        prediction = snake_step(&game, direction);
        if (scanf("%d %d", &response_row, &response_col) != 2) {
            return 0;
        }

        if (response_row == 100 && response_col == 100) {
            game = before_move;
            print_final_state(&game);
            return 0;
        }

        if (prediction.collision != SNAKE_COLLISION_NONE) {
            fprintf(stderr, "本地预测发生碰撞，但裁判要求继续。\n");
            return 1;
        }

        if (response_row == 20 && response_col == 20) {
            continue;
        }
        if (response_row > 0 && response_row < 19 &&
            response_col > 0 && response_col < 19) {
            if (!snake_set_food(&game, response_row, response_col)) {
                fprintf(stderr, "裁判给出的食物坐标不可用：%d %d。\n",
                        response_row, response_col);
                return 1;
            }
            continue;
        }

        fprintf(stderr, "无法识别裁判响应：%d %d。\n", response_row, response_col);
        return 1;
    }
}
