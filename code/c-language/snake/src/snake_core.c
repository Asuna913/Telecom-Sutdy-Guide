#include "snake_core.h"

#include <stdio.h>
#include <string.h>

static void set_error(char *error, size_t error_size, const char *message)
{
    if (error != NULL && error_size > 0) {
        snprintf(error, error_size, "%s", message);
    }
}

int snake_point_equal(SnakePoint a, SnakePoint b)
{
    return a.row == b.row && a.col == b.col;
}

int snake_inside(int row, int col)
{
    return row >= 0 && row < SNAKE_ROWS && col >= 0 && col < SNAKE_COLS;
}

int snake_is_opposite(SnakeDirection a, SnakeDirection b)
{
    return ((int)a + 2) % 4 == (int)b;
}

SnakeDirection snake_opposite(SnakeDirection direction)
{
    return (SnakeDirection)(((int)direction + 2) % 4);
}

char snake_direction_char(SnakeDirection direction)
{
    static const char chars[] = {'W', 'D', 'S', 'A'};
    if (direction < SNAKE_UP || direction > SNAKE_LEFT) {
        return 'W';
    }
    return chars[direction];
}

int snake_direction_from_char(char ch, SnakeDirection *direction)
{
    SnakeDirection value;

    switch (ch) {
    case 'W':
    case 'w':
        value = SNAKE_UP;
        break;
    case 'D':
    case 'd':
        value = SNAKE_RIGHT;
        break;
    case 'S':
    case 's':
        value = SNAKE_DOWN;
        break;
    case 'A':
    case 'a':
        value = SNAKE_LEFT;
        break;
    default:
        return 0;
    }

    if (direction != NULL) {
        *direction = value;
    }
    return 1;
}

SnakePoint snake_next_point(SnakePoint point, SnakeDirection direction)
{
    static const int dr[] = {-1, 0, 1, 0};
    static const int dc[] = {0, 1, 0, -1};

    if (direction >= SNAKE_UP && direction <= SNAKE_LEFT) {
        point.row += dr[direction];
        point.col += dc[direction];
    }
    return point;
}

static int adjacent(SnakePoint a, SnakePoint b)
{
    int dr = a.row - b.row;
    int dc = a.col - b.col;
    if (dr < 0) {
        dr = -dr;
    }
    if (dc < 0) {
        dc = -dc;
    }
    return dr + dc == 1;
}

int snake_init_from_rows(SnakeGame *game,
                         char rows[SNAKE_ROWS][SNAKE_COLS + 1],
                         int growth_interval,
                         char *error,
                         size_t error_size)
{
    SnakePoint head = {-1, -1};
    SnakePoint bodies[2];
    int head_count = 0;
    int body_count = 0;
    int obstacle_count = 0;
    int order = -1;
    int row;
    int col;

    if (game == NULL || rows == NULL) {
        set_error(error, error_size, "地图参数为空");
        return 0;
    }
    if (growth_interval <= 0) {
        set_error(error, error_size, "N 必须为正整数");
        return 0;
    }

    memset(game, 0, sizeof(*game));
    for (row = 0; row < SNAKE_ROWS; ++row) {
        if (strlen(rows[row]) != SNAKE_COLS) {
            set_error(error, error_size, "每行地图必须恰好包含 20 个字符");
            return 0;
        }
        for (col = 0; col < SNAKE_COLS; ++col) {
            char cell = rows[row][col];
            switch (cell) {
            case '#':
            case '.':
            case 'F':
                game->terrain[row][col] = cell;
                break;
            case 'O':
                game->terrain[row][col] = cell;
                ++obstacle_count;
                break;
            case 'H':
                game->terrain[row][col] = '.';
                head.row = row;
                head.col = col;
                ++head_count;
                break;
            case 'B':
                game->terrain[row][col] = '.';
                if (body_count < 2) {
                    bodies[body_count].row = row;
                    bodies[body_count].col = col;
                }
                ++body_count;
                break;
            default:
                set_error(error, error_size, "地图含有未定义字符");
                return 0;
            }
        }
    }

    if (head_count != 1) {
        set_error(error, error_size, "地图必须恰好包含一个蛇头 H");
        return 0;
    }
    if (body_count != 2) {
        set_error(error, error_size, "初始地图必须恰好包含两节蛇身 B");
        return 0;
    }
    if (obstacle_count != 10) {
        set_error(error, error_size, "地图必须恰好包含 10 个障碍 O");
        return 0;
    }

    if (adjacent(head, bodies[0]) && adjacent(bodies[0], bodies[1])) {
        order = 0;
    }
    if (adjacent(head, bodies[1]) && adjacent(bodies[1], bodies[0])) {
        if (order != -1) {
            set_error(error, error_size, "初始蛇身顺序不唯一");
            return 0;
        }
        order = 1;
    }
    if (order == -1) {
        set_error(error, error_size, "H 与两节 B 必须形成连续蛇身");
        return 0;
    }

    game->body[0] = head;
    game->body[1] = bodies[order];
    game->body[2] = bodies[1 - order];
    game->length = 3;
    game->direction = SNAKE_UP;
    game->score = 0;
    game->move_count = 0;
    game->growth_interval = growth_interval;
    set_error(error, error_size, "");
    return 1;
}

int snake_body_index(const SnakeGame *game, int row, int col)
{
    int i;
    if (game == NULL) {
        return -1;
    }
    for (i = 0; i < game->length; ++i) {
        if (game->body[i].row == row && game->body[i].col == col) {
            return i;
        }
    }
    return -1;
}

int snake_has_food(const SnakeGame *game, SnakePoint *food)
{
    int row;
    int col;
    if (game == NULL) {
        return 0;
    }
    for (row = 0; row < SNAKE_ROWS; ++row) {
        for (col = 0; col < SNAKE_COLS; ++col) {
            if (game->terrain[row][col] == 'F') {
                if (food != NULL) {
                    food->row = row;
                    food->col = col;
                }
                return 1;
            }
        }
    }
    return 0;
}

int snake_set_food(SnakeGame *game, int row, int col)
{
    if (game == NULL || !snake_inside(row, col)) {
        return 0;
    }
    if (game->terrain[row][col] != '.' || snake_body_index(game, row, col) >= 0) {
        return 0;
    }
    game->terrain[row][col] = 'F';
    return 1;
}

int snake_clear_food_at(SnakeGame *game, int row, int col)
{
    if (game == NULL || !snake_inside(row, col) || game->terrain[row][col] != 'F') {
        return 0;
    }
    game->terrain[row][col] = '.';
    return 1;
}

int snake_will_grow(const SnakeGame *game, SnakeDirection direction)
{
    SnakePoint next;
    int ate;
    int periodic;

    if (game == NULL || game->growth_interval <= 0) {
        return 0;
    }
    next = snake_next_point(game->body[0], direction);
    ate = snake_inside(next.row, next.col) && game->terrain[next.row][next.col] == 'F';
    periodic = (game->move_count + 1) % game->growth_interval == 0;
    return ate || periodic;
}

SnakeCollision snake_collision_for_move(const SnakeGame *game,
                                        SnakeDirection direction)
{
    SnakePoint next;
    int occupied_index;
    int grow;
    char cell;

    if (game == NULL || game->length <= 0) {
        return SNAKE_COLLISION_BOUNDARY;
    }
    if (direction < SNAKE_UP || direction > SNAKE_LEFT) {
        return SNAKE_COLLISION_BOUNDARY;
    }
    if (snake_is_opposite(game->direction, direction)) {
        return SNAKE_COLLISION_REVERSE;
    }

    next = snake_next_point(game->body[0], direction);
    if (!snake_inside(next.row, next.col)) {
        return SNAKE_COLLISION_BOUNDARY;
    }
    cell = game->terrain[next.row][next.col];
    if (cell == '#') {
        return SNAKE_COLLISION_WALL;
    }
    if (cell == 'O') {
        return SNAKE_COLLISION_OBSTACLE;
    }

    grow = snake_will_grow(game, direction);
    occupied_index = snake_body_index(game, next.row, next.col);
    if (occupied_index >= 0 && !(occupied_index == game->length - 1 && !grow)) {
        return SNAKE_COLLISION_SELF;
    }
    return SNAKE_COLLISION_NONE;
}

SnakeStepResult snake_step(SnakeGame *game, SnakeDirection direction)
{
    SnakeStepResult result = {SNAKE_COLLISION_NONE, 0, 0};
    SnakePoint next;
    int i;

    result.collision = snake_collision_for_move(game, direction);
    if (result.collision != SNAKE_COLLISION_NONE) {
        return result;
    }

    next = snake_next_point(game->body[0], direction);
    result.ate_food = game->terrain[next.row][next.col] == 'F';
    result.grew = snake_will_grow(game, direction);

    if (result.grew && game->length < SNAKE_MAX_CELLS) {
        for (i = game->length; i > 0; --i) {
            game->body[i] = game->body[i - 1];
        }
        ++game->length;
    } else {
        for (i = game->length - 1; i > 0; --i) {
            game->body[i] = game->body[i - 1];
        }
        result.grew = 0;
    }
    game->body[0] = next;
    game->direction = direction;
    ++game->move_count;

    if (result.ate_food) {
        game->terrain[next.row][next.col] = '.';
        game->score += 10;
    }
    return result;
}

void snake_render(const SnakeGame *game,
                  char rows[SNAKE_ROWS][SNAKE_COLS + 1])
{
    int row;
    int i;
    if (game == NULL || rows == NULL) {
        return;
    }
    for (row = 0; row < SNAKE_ROWS; ++row) {
        memcpy(rows[row], game->terrain[row], SNAKE_COLS);
        rows[row][SNAKE_COLS] = '\0';
    }
    for (i = game->length - 1; i >= 1; --i) {
        rows[game->body[i].row][game->body[i].col] = 'B';
    }
    rows[game->body[0].row][game->body[0].col] = 'H';
}
