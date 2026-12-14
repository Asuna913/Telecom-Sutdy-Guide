#include "snake_ai.h"
#include "snake_core.h"

#include <stdio.h>
#include <string.h>

static int tests_run;
static int tests_failed;

#define CHECK(condition) do {                                                   \
    ++tests_run;                                                                \
    if (!(condition)) {                                                         \
        ++tests_failed;                                                         \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition);   \
    }                                                                           \
} while (0)

static void make_base_game(SnakeGame *game, int growth_interval)
{
    int row;
    int col;
    memset(game, 0, sizeof(*game));
    for (row = 0; row < SNAKE_ROWS; ++row) {
        for (col = 0; col < SNAKE_COLS; ++col) {
            game->terrain[row][col] =
                (row == 0 || row == SNAKE_ROWS - 1 ||
                 col == 0 || col == SNAKE_COLS - 1) ? '#' : '.';
        }
    }
    game->body[0] = (SnakePoint){10, 10};
    game->body[1] = (SnakePoint){11, 10};
    game->body[2] = (SnakePoint){12, 10};
    game->length = 3;
    game->direction = SNAKE_UP;
    game->growth_interval = growth_interval;
}

static void make_valid_rows(char rows[SNAKE_ROWS][SNAKE_COLS + 1])
{
    int row;
    int col;
    static const SnakePoint obstacles[10] = {
        {2, 2}, {2, 5}, {2, 8}, {2, 11}, {2, 14},
        {17, 3}, {17, 6}, {17, 9}, {17, 12}, {17, 15}
    };

    for (row = 0; row < SNAKE_ROWS; ++row) {
        for (col = 0; col < SNAKE_COLS; ++col) {
            rows[row][col] =
                (row == 0 || row == SNAKE_ROWS - 1 ||
                 col == 0 || col == SNAKE_COLS - 1) ? '#' : '.';
        }
        rows[row][SNAKE_COLS] = '\0';
    }
    for (row = 0; row < 10; ++row) {
        rows[obstacles[row].row][obstacles[row].col] = 'O';
    }
    rows[10][10] = 'H';
    rows[11][10] = 'B';
    rows[12][10] = 'B';
    rows[5][5] = 'F';
}

static void test_map_initialization(void)
{
    char rows[SNAKE_ROWS][SNAKE_COLS + 1];
    char error[128];
    SnakeGame game;

    make_valid_rows(rows);
    CHECK(snake_init_from_rows(&game, rows, 5, error, sizeof(error)));
    CHECK(game.length == 3);
    CHECK(game.direction == SNAKE_UP);
    CHECK(snake_point_equal(game.body[0], (SnakePoint){10, 10}));
    CHECK(snake_point_equal(game.body[1], (SnakePoint){11, 10}));
    CHECK(snake_point_equal(game.body[2], (SnakePoint){12, 10}));
    CHECK(game.terrain[10][10] == '.');
    CHECK(game.terrain[5][5] == 'F');

    make_valid_rows(rows);
    rows[10][10] = '.';
    CHECK(!snake_init_from_rows(&game, rows, 5, error, sizeof(error)));

    make_valid_rows(rows);
    rows[12][10] = '.';
    CHECK(!snake_init_from_rows(&game, rows, 5, error, sizeof(error)));

    make_valid_rows(rows);
    rows[12][10] = '.';
    rows[12][11] = 'B';
    CHECK(!snake_init_from_rows(&game, rows, 5, error, sizeof(error)));

    make_valid_rows(rows);
    rows[2][2] = '.';
    CHECK(!snake_init_from_rows(&game, rows, 5, error, sizeof(error)));

    make_valid_rows(rows);
    rows[3][3] = 'X';
    CHECK(!snake_init_from_rows(&game, rows, 5, error, sizeof(error)));

    make_valid_rows(rows);
    CHECK(!snake_init_from_rows(&game, rows, 0, error, sizeof(error)));
}

static void test_movement_and_growth(void)
{
    SnakeGame game;
    SnakeStepResult result;

    make_base_game(&game, 5);
    result = snake_step(&game, SNAKE_UP);
    CHECK(result.collision == SNAKE_COLLISION_NONE);
    CHECK(!result.grew && !result.ate_food);
    CHECK(game.length == 3 && game.move_count == 1);
    CHECK(snake_point_equal(game.body[0], (SnakePoint){9, 10}));
    CHECK(snake_point_equal(game.body[2], (SnakePoint){11, 10}));

    make_base_game(&game, 5);
    game.terrain[9][10] = 'F';
    result = snake_step(&game, SNAKE_UP);
    CHECK(result.ate_food && result.grew);
    CHECK(game.length == 4 && game.score == 10);
    CHECK(game.terrain[9][10] == '.');
    CHECK(snake_point_equal(game.body[3], (SnakePoint){12, 10}));

    make_base_game(&game, 2);
    CHECK(!snake_step(&game, SNAKE_UP).grew);
    result = snake_step(&game, SNAKE_UP);
    CHECK(result.grew && !result.ate_food);
    CHECK(game.length == 4 && game.score == 0 && game.move_count == 2);

    make_base_game(&game, 1);
    game.terrain[9][10] = 'F';
    result = snake_step(&game, SNAKE_UP);
    CHECK(result.grew && result.ate_food);
    CHECK(game.length == 4);
    CHECK(game.score == 10);
}

static void test_collisions_and_atomicity(void)
{
    SnakeGame game;
    SnakeGame before;
    SnakeStepResult result;

    make_base_game(&game, 20);
    before = game;
    result = snake_step(&game, SNAKE_DOWN);
    CHECK(result.collision == SNAKE_COLLISION_REVERSE);
    CHECK(memcmp(&game, &before, sizeof(game)) == 0);

    make_base_game(&game, 20);
    game.body[0] = (SnakePoint){1, 10};
    game.body[1] = (SnakePoint){2, 10};
    game.body[2] = (SnakePoint){3, 10};
    CHECK(snake_step(&game, SNAKE_UP).collision == SNAKE_COLLISION_WALL);

    make_base_game(&game, 20);
    game.terrain[9][10] = 'O';
    CHECK(snake_step(&game, SNAKE_UP).collision == SNAKE_COLLISION_OBSTACLE);

    make_base_game(&game, 20);
    game.terrain[0][10] = '.';
    game.body[0] = (SnakePoint){0, 10};
    game.body[1] = (SnakePoint){1, 10};
    game.body[2] = (SnakePoint){2, 10};
    CHECK(snake_step(&game, SNAKE_UP).collision == SNAKE_COLLISION_BOUNDARY);

    make_base_game(&game, 20);
    game.body[0] = (SnakePoint){5, 5};
    game.body[1] = (SnakePoint){5, 4};
    game.body[2] = (SnakePoint){6, 4};
    game.body[3] = (SnakePoint){6, 5};
    game.length = 4;
    game.direction = SNAKE_RIGHT;
    result = snake_step(&game, SNAKE_DOWN);
    CHECK(result.collision == SNAKE_COLLISION_NONE);
    CHECK(snake_point_equal(game.body[0], (SnakePoint){6, 5}));

    make_base_game(&game, 1);
    game.body[0] = (SnakePoint){5, 5};
    game.body[1] = (SnakePoint){5, 4};
    game.body[2] = (SnakePoint){6, 4};
    game.body[3] = (SnakePoint){6, 5};
    game.length = 4;
    game.direction = SNAKE_RIGHT;
    CHECK(snake_step(&game, SNAKE_DOWN).collision == SNAKE_COLLISION_SELF);
}

static void test_render_and_food(void)
{
    SnakeGame game;
    char rows[SNAKE_ROWS][SNAKE_COLS + 1];
    int row;
    int col;
    int heads = 0;
    int bodies = 0;

    make_base_game(&game, 5);
    CHECK(snake_set_food(&game, 8, 8));
    CHECK(!snake_set_food(&game, 10, 10));
    CHECK(!snake_set_food(&game, 0, 0));
    snake_render(&game, rows);
    for (row = 0; row < SNAKE_ROWS; ++row) {
        CHECK((int)strlen(rows[row]) == SNAKE_COLS);
        for (col = 0; col < SNAKE_COLS; ++col) {
            heads += rows[row][col] == 'H';
            bodies += rows[row][col] == 'B';
        }
    }
    CHECK(heads == 1);
    CHECK(bodies == game.length - 1);
    CHECK(rows[8][8] == 'F');
}

static void test_ai(void)
{
    SnakeGame game;
    SnakeDirection choice;

    make_base_game(&game, 50);
    game.terrain[8][10] = 'F';
    choice = snake_ai_choose(&game);
    CHECK(choice == SNAKE_UP);
    CHECK(!snake_is_opposite(game.direction, choice));
    CHECK(snake_collision_for_move(&game, choice) == SNAKE_COLLISION_NONE);

    make_base_game(&game, 50);
    game.terrain[9][10] = 'O';
    game.terrain[10][9] = 'O';
    game.terrain[8][11] = 'F';
    choice = snake_ai_choose(&game);
    CHECK(choice == SNAKE_RIGHT);
    CHECK(!snake_is_opposite(game.direction, choice));

    make_base_game(&game, 50);
    game.terrain[9][10] = 'O';
    game.terrain[10][9] = 'O';
    game.terrain[10][11] = 'O';
    choice = snake_ai_choose(&game);
    CHECK(choice == game.direction);
}

int main(void)
{
    test_map_initialization();
    test_movement_and_growth();
    test_collisions_and_atomicity();
    test_render_and_food();
    test_ai();

    if (tests_failed == 0) {
        printf("All %d checks passed.\n", tests_run);
        return 0;
    }
    fprintf(stderr, "%d of %d checks failed.\n", tests_failed, tests_run);
    return 1;
}
