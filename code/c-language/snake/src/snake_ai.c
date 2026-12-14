#include "snake_ai.h"

#include <limits.h>
#include <string.h>

typedef struct {
    SnakeDirection first;
    int food_distance;
    int tail_reachable;
    int area;
    int exits;
    int food_reachable;
    int straight;
    int safe_food;
} MoveScore;

static int blocked_cell(const SnakeGame *game, int row, int col, int allow_tail)
{
    int index;
    char cell;

    if (!snake_inside(row, col)) {
        return 1;
    }
    cell = game->terrain[row][col];
    if (cell == '#' || cell == 'O') {
        return 1;
    }
    index = snake_body_index(game, row, col);
    if (index < 0) {
        return 0;
    }
    return !(allow_tail && index == game->length - 1);
}

static int bfs(const SnakeGame *game,
               SnakePoint start,
               SnakePoint target,
               int allow_tail,
               SnakeDirection path[SNAKE_MAX_CELLS],
               int *path_length,
               int *reachable_count)
{
    SnakePoint queue[SNAKE_MAX_CELLS];
    int visited[SNAKE_ROWS][SNAKE_COLS];
    SnakePoint parent[SNAKE_ROWS][SNAKE_COLS];
    SnakeDirection parent_dir[SNAKE_ROWS][SNAKE_COLS];
    int front = 0;
    int back = 0;
    int reached = 0;
    int count = 0;
    int i;

    memset(visited, 0, sizeof(visited));
    queue[back++] = start;
    visited[start.row][start.col] = 1;

    while (front < back) {
        SnakePoint current = queue[front++];
        ++count;
        if (snake_point_equal(current, target)) {
            reached = 1;
        }
        for (i = 0; i < 4; ++i) {
            SnakeDirection direction = (SnakeDirection)i;
            SnakePoint next = snake_next_point(current, direction);
            if (!snake_inside(next.row, next.col) || visited[next.row][next.col]) {
                continue;
            }
            if (!snake_point_equal(next, target) &&
                blocked_cell(game, next.row, next.col, allow_tail)) {
                continue;
            }
            if (snake_point_equal(next, target)) {
                char cell = game->terrain[next.row][next.col];
                if (cell == '#' || cell == 'O') {
                    continue;
                }
                if (snake_body_index(game, next.row, next.col) >= 0 &&
                    !(allow_tail && snake_point_equal(next, game->body[game->length - 1]))) {
                    continue;
                }
            }
            visited[next.row][next.col] = 1;
            parent[next.row][next.col] = current;
            parent_dir[next.row][next.col] = direction;
            queue[back++] = next;
        }
    }

    if (reachable_count != NULL) {
        *reachable_count = count;
    }
    if (!reached) {
        if (path_length != NULL) {
            *path_length = 0;
        }
        return 0;
    }

    if (path != NULL && path_length != NULL) {
        SnakeDirection reverse_path[SNAKE_MAX_CELLS];
        SnakePoint current = target;
        int length = 0;
        while (!snake_point_equal(current, start) && length < SNAKE_MAX_CELLS) {
            reverse_path[length++] = parent_dir[current.row][current.col];
            current = parent[current.row][current.col];
        }
        for (i = 0; i < length; ++i) {
            path[i] = reverse_path[length - 1 - i];
        }
        *path_length = length;
    }
    return 1;
}

static int reachable_area(const SnakeGame *game)
{
    SnakePoint queue[SNAKE_MAX_CELLS];
    int visited[SNAKE_ROWS][SNAKE_COLS];
    int front = 0;
    int back = 0;
    int count = 0;
    int i;

    memset(visited, 0, sizeof(visited));
    queue[back++] = game->body[0];
    visited[game->body[0].row][game->body[0].col] = 1;
    while (front < back) {
        SnakePoint current = queue[front++];
        ++count;
        for (i = 0; i < 4; ++i) {
            SnakePoint next = snake_next_point(current, (SnakeDirection)i);
            if (!snake_inside(next.row, next.col) || visited[next.row][next.col]) {
                continue;
            }
            if (blocked_cell(game, next.row, next.col, 0)) {
                continue;
            }
            visited[next.row][next.col] = 1;
            queue[back++] = next;
        }
    }
    return count;
}

static int legal_exit_count(const SnakeGame *game)
{
    int count = 0;
    int i;
    for (i = 0; i < 4; ++i) {
        SnakeDirection direction = (SnakeDirection)i;
        if (!snake_is_opposite(game->direction, direction) &&
            snake_collision_for_move(game, direction) == SNAKE_COLLISION_NONE) {
            ++count;
        }
    }
    return count;
}

static int tail_is_reachable(const SnakeGame *game)
{
    SnakeDirection unused[SNAKE_MAX_CELLS];
    int unused_length = 0;
    return bfs(game, game->body[0], game->body[game->length - 1], 1,
               unused, &unused_length, NULL);
}

static int food_path(const SnakeGame *game,
                     SnakeDirection path[SNAKE_MAX_CELLS],
                     int *length)
{
    SnakePoint food;
    if (!snake_has_food(game, &food)) {
        *length = 0;
        return 0;
    }
    return bfs(game, game->body[0], food, 0, path, length, NULL);
}

static MoveScore evaluate_move(const SnakeGame *game, SnakeDirection first)
{
    MoveScore score;
    SnakeGame after = *game;
    SnakeStepResult first_result;
    SnakeDirection path[SNAKE_MAX_CELLS];
    int path_length = 0;
    int i;
    int path_valid = 1;

    memset(&score, 0, sizeof(score));
    score.first = first;
    score.food_distance = INT_MAX / 2;
    score.straight = first == game->direction;

    first_result = snake_step(&after, first);
    if (first_result.collision != SNAKE_COLLISION_NONE) {
        return score;
    }

    if (first_result.ate_food) {
        score.food_distance = 1;
    } else if (food_path(&after, path, &path_length)) {
        SnakeGame replay = after;
        score.food_reachable = 1;
        score.food_distance = path_length + 1;
        for (i = 0; i < path_length; ++i) {
            SnakeStepResult result = snake_step(&replay, path[i]);
            if (result.collision != SNAKE_COLLISION_NONE) {
                path_valid = 0;
                break;
            }
        }
        if (path_valid && replay.score > game->score) {
            after = replay;
        } else {
            path_valid = 0;
        }
    } else {
        path_valid = 0;
    }

    if (first_result.ate_food || path_valid) {
        score.tail_reachable = tail_is_reachable(&after);
        score.area = reachable_area(&after);
        score.exits = legal_exit_count(&after);
        score.safe_food = score.tail_reachable &&
                          (score.exits > 0 || after.length == SNAKE_MAX_CELLS);
        score.food_reachable = 1;
    }

    if (!score.safe_food) {
        SnakePoint food;
        score.tail_reachable = tail_is_reachable(&after);
        score.area = reachable_area(&after);
        score.exits = legal_exit_count(&after);
        if (snake_has_food(&after, &food)) {
            SnakeDirection unused[SNAKE_MAX_CELLS];
            int distance = 0;
            score.food_reachable = bfs(&after, after.body[0], food, 0,
                                       unused, &distance, NULL);
            if (score.food_reachable) {
                score.food_distance = distance + 1;
            }
        }
    }
    return score;
}

static int better_safe_food(const MoveScore *candidate, const MoveScore *best)
{
    if (candidate->food_distance != best->food_distance) {
        return candidate->food_distance < best->food_distance;
    }
    if (candidate->area != best->area) {
        return candidate->area > best->area;
    }
    if (candidate->exits != best->exits) {
        return candidate->exits > best->exits;
    }
    return candidate->straight > best->straight;
}

static int better_survival(const MoveScore *candidate, const MoveScore *best)
{
    if (candidate->tail_reachable != best->tail_reachable) {
        return candidate->tail_reachable > best->tail_reachable;
    }
    if (candidate->area != best->area) {
        return candidate->area > best->area;
    }
    if (candidate->exits != best->exits) {
        return candidate->exits > best->exits;
    }
    if (candidate->food_reachable != best->food_reachable) {
        return candidate->food_reachable > best->food_reachable;
    }
    if (candidate->food_distance != best->food_distance) {
        return candidate->food_distance < best->food_distance;
    }
    return candidate->straight > best->straight;
}

SnakeDirection snake_ai_choose(const SnakeGame *game)
{
    SnakeDirection order[4];
    MoveScore scores[3];
    int score_count = 0;
    int i;
    int best = -1;

    if (game == NULL) {
        return SNAKE_UP;
    }
    order[0] = game->direction;
    order[1] = (SnakeDirection)(((int)game->direction + 3) % 4);
    order[2] = (SnakeDirection)(((int)game->direction + 1) % 4);
    order[3] = snake_opposite(game->direction);

    for (i = 0; i < 3; ++i) {
        SnakeDirection direction = order[i];
        if (snake_collision_for_move(game, direction) == SNAKE_COLLISION_NONE) {
            scores[score_count++] = evaluate_move(game, direction);
        }
    }
    if (score_count == 0) {
        return game->direction;
    }

    for (i = 0; i < score_count; ++i) {
        if (!scores[i].safe_food) {
            continue;
        }
        if (best < 0 || !scores[best].safe_food ||
            better_safe_food(&scores[i], &scores[best])) {
            best = i;
        }
    }
    if (best >= 0) {
        return scores[best].first;
    }

    best = 0;
    for (i = 1; i < score_count; ++i) {
        if (better_survival(&scores[i], &scores[best])) {
            best = i;
        }
    }
    return scores[best].first;
}
