#ifndef SNAKE_CORE_H
#define SNAKE_CORE_H

#include <stddef.h>

#define SNAKE_ROWS 20
#define SNAKE_COLS 20
#define SNAKE_MAX_CELLS (SNAKE_ROWS * SNAKE_COLS)

typedef struct {
    int row;
    int col;
} SnakePoint;

typedef enum {
    SNAKE_UP = 0,
    SNAKE_RIGHT = 1,
    SNAKE_DOWN = 2,
    SNAKE_LEFT = 3
} SnakeDirection;

typedef enum {
    SNAKE_COLLISION_NONE = 0,
    SNAKE_COLLISION_REVERSE,
    SNAKE_COLLISION_BOUNDARY,
    SNAKE_COLLISION_WALL,
    SNAKE_COLLISION_OBSTACLE,
    SNAKE_COLLISION_SELF
} SnakeCollision;

typedef struct {
    SnakeCollision collision;
    int ate_food;
    int grew;
} SnakeStepResult;

typedef struct {
    char terrain[SNAKE_ROWS][SNAKE_COLS];
    SnakePoint body[SNAKE_MAX_CELLS];
    int length;
    SnakeDirection direction;
    int score;
    int move_count;
    int growth_interval;
} SnakeGame;

int snake_point_equal(SnakePoint a, SnakePoint b);
int snake_inside(int row, int col);
int snake_is_opposite(SnakeDirection a, SnakeDirection b);
SnakeDirection snake_opposite(SnakeDirection direction);
char snake_direction_char(SnakeDirection direction);
int snake_direction_from_char(char ch, SnakeDirection *direction);
SnakePoint snake_next_point(SnakePoint point, SnakeDirection direction);

int snake_init_from_rows(SnakeGame *game,
                         char rows[SNAKE_ROWS][SNAKE_COLS + 1],
                         int growth_interval,
                         char *error,
                         size_t error_size);
int snake_body_index(const SnakeGame *game, int row, int col);
int snake_has_food(const SnakeGame *game, SnakePoint *food);
int snake_set_food(SnakeGame *game, int row, int col);
int snake_clear_food_at(SnakeGame *game, int row, int col);
int snake_will_grow(const SnakeGame *game, SnakeDirection direction);
SnakeCollision snake_collision_for_move(const SnakeGame *game,
                                        SnakeDirection direction);
SnakeStepResult snake_step(SnakeGame *game, SnakeDirection direction);
void snake_render(const SnakeGame *game,
                  char rows[SNAKE_ROWS][SNAKE_COLS + 1]);

#endif
