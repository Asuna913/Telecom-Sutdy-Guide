#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "snake_core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WINDOW_CLASS_NAME "C-Snake-Game"
#define GAME_TIMER_ID 1
#define GAME_TIMER_MS 130
#define HUD_HEIGHT 82
#define DEFAULT_GROWTH_INTERVAL 5

typedef struct {
    SnakeGame game;
    SnakeDirection pending_direction;
    int running;
    int won;
    int growth_interval;
} AppState;

static AppState app;

static int all_empty_cells_reachable(const SnakeGame *game)
{
    SnakePoint queue[SNAKE_MAX_CELLS];
    int visited[SNAKE_ROWS][SNAKE_COLS] = {{0}};
    int front = 0;
    int back = 0;
    int reachable = 0;
    int empty_count = 0;
    int row;
    int col;

    queue[back++] = game->body[0];
    visited[game->body[0].row][game->body[0].col] = 1;
    while (front < back) {
        SnakePoint point = queue[front++];
        int direction;
        ++reachable;
        for (direction = 0; direction < 4; ++direction) {
            SnakePoint next = snake_next_point(point, (SnakeDirection)direction);
            char cell;
            if (!snake_inside(next.row, next.col) || visited[next.row][next.col]) {
                continue;
            }
            cell = game->terrain[next.row][next.col];
            if (cell == '#' || cell == 'O') {
                continue;
            }
            visited[next.row][next.col] = 1;
            queue[back++] = next;
        }
    }

    for (row = 0; row < SNAKE_ROWS; ++row) {
        for (col = 0; col < SNAKE_COLS; ++col) {
            char cell = game->terrain[row][col];
            if (cell != '#' && cell != 'O') {
                ++empty_count;
            }
        }
    }
    return reachable == empty_count;
}

static int place_random_food(SnakeGame *game)
{
    SnakePoint cells[SNAKE_MAX_CELLS];
    int count = 0;
    int row;
    int col;

    for (row = 1; row < SNAKE_ROWS - 1; ++row) {
        for (col = 1; col < SNAKE_COLS - 1; ++col) {
            if (game->terrain[row][col] == '.' &&
                snake_body_index(game, row, col) < 0) {
                cells[count].row = row;
                cells[count].col = col;
                ++count;
            }
        }
    }
    if (count == 0) {
        return 0;
    }
    cells[0] = cells[rand() % count];
    return snake_set_food(game, cells[0].row, cells[0].col);
}

static void new_game(HWND hwnd)
{
    int attempts;
    int row;
    int col;

    for (attempts = 0; attempts < 1000; ++attempts) {
        int obstacles = 0;
        memset(&app.game, 0, sizeof(app.game));
        for (row = 0; row < SNAKE_ROWS; ++row) {
            for (col = 0; col < SNAKE_COLS; ++col) {
                app.game.terrain[row][col] =
                    (row == 0 || row == SNAKE_ROWS - 1 ||
                     col == 0 || col == SNAKE_COLS - 1) ? '#' : '.';
            }
        }
        app.game.body[0] = (SnakePoint){10, 10};
        app.game.body[1] = (SnakePoint){11, 10};
        app.game.body[2] = (SnakePoint){12, 10};
        app.game.length = 3;
        app.game.direction = SNAKE_UP;
        app.game.growth_interval = app.growth_interval;

        while (obstacles < 10) {
            int obstacle_row = 1 + rand() % (SNAKE_ROWS - 2);
            int obstacle_col = 1 + rand() % (SNAKE_COLS - 2);
            if (app.game.terrain[obstacle_row][obstacle_col] != '.' ||
                snake_body_index(&app.game, obstacle_row, obstacle_col) >= 0 ||
                (obstacle_row == 9 && obstacle_col == 10)) {
                continue;
            }
            app.game.terrain[obstacle_row][obstacle_col] = 'O';
            ++obstacles;
        }
        if (all_empty_cells_reachable(&app.game)) {
            break;
        }
    }

    place_random_food(&app.game);
    app.pending_direction = SNAKE_UP;
    app.running = 1;
    app.won = 0;
    SetTimer(hwnd, GAME_TIMER_ID, GAME_TIMER_MS, NULL);
    InvalidateRect(hwnd, NULL, FALSE);
}

static void stop_game(HWND hwnd, int won)
{
    app.running = 0;
    app.won = won;
    KillTimer(hwnd, GAME_TIMER_ID);
    InvalidateRect(hwnd, NULL, FALSE);
}

static void draw_cell(HDC dc, RECT rect, COLORREF fill, COLORREF border)
{
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ old_brush = SelectObject(dc, brush);
    HGDIOBJ old_pen = SelectObject(dc, pen);
    Rectangle(dc, rect.left, rect.top, rect.right + 1, rect.bottom + 1);
    SelectObject(dc, old_brush);
    SelectObject(dc, old_pen);
    DeleteObject(brush);
    DeleteObject(pen);
}

static void paint_game(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC window_dc = BeginPaint(hwnd, &ps);
    RECT client;
    HDC memory_dc;
    HBITMAP bitmap;
    HGDIOBJ old_bitmap;
    HBRUSH background;
    HFONT font;
    HFONT title_font;
    HGDIOBJ old_font;
    int board_space_width;
    int board_space_height;
    int cell_size;
    int board_left;
    int board_top;
    int row;
    int col;
    char rendered[SNAKE_ROWS][SNAKE_COLS + 1];
    char hud[160];

    GetClientRect(hwnd, &client);
    memory_dc = CreateCompatibleDC(window_dc);
    bitmap = CreateCompatibleBitmap(window_dc, client.right, client.bottom);
    old_bitmap = SelectObject(memory_dc, bitmap);
    background = CreateSolidBrush(RGB(24, 29, 36));
    FillRect(memory_dc, &client, background);
    DeleteObject(background);

    SetBkMode(memory_dc, TRANSPARENT);
    SetTextColor(memory_dc, RGB(236, 240, 241));
    font = CreateFontA(19, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    title_font = CreateFontA(27, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Microsoft YaHei");
    old_font = SelectObject(memory_dc, title_font);
    TextOutA(memory_dc, 18, 10, "SNAKE", 5);
    SelectObject(memory_dc, font);
    snprintf(hud, sizeof(hud), "Score: %d    Length: %d    N: %d",
             app.game.score, app.game.length, app.growth_interval);
    TextOutA(memory_dc, 135, 14, hud, (int)strlen(hud));
    TextOutA(memory_dc, 18, 47, "W/A/S/D: Move    R: Restart    Esc: Exit",
             (int)strlen("W/A/S/D: Move    R: Restart    Esc: Exit"));

    board_space_width = client.right - 24;
    board_space_height = client.bottom - HUD_HEIGHT - 12;
    cell_size = board_space_width / SNAKE_COLS;
    if (board_space_height / SNAKE_ROWS < cell_size) {
        cell_size = board_space_height / SNAKE_ROWS;
    }
    if (cell_size < 1) {
        cell_size = 1;
    }
    board_left = (client.right - cell_size * SNAKE_COLS) / 2;
    board_top = HUD_HEIGHT + (board_space_height - cell_size * SNAKE_ROWS) / 2;

    snake_render(&app.game, rendered);
    for (row = 0; row < SNAKE_ROWS; ++row) {
        for (col = 0; col < SNAKE_COLS; ++col) {
            RECT cell = {
                board_left + col * cell_size,
                board_top + row * cell_size,
                board_left + (col + 1) * cell_size - 1,
                board_top + (row + 1) * cell_size - 1
            };
            char value = rendered[row][col];
            COLORREF fill = RGB(45, 55, 64);
            COLORREF border = RGB(58, 69, 78);
            if (value == '#') {
                fill = RGB(93, 109, 126);
                border = RGB(117, 134, 150);
            } else if (value == 'O') {
                fill = RGB(127, 85, 57);
                border = RGB(170, 115, 72);
            } else if (value == 'B') {
                fill = RGB(46, 184, 114);
                border = RGB(30, 130, 80);
            } else if (value == 'H') {
                fill = RGB(86, 224, 135);
                border = RGB(30, 130, 80);
            }
            draw_cell(memory_dc, cell, fill, border);
            if (value == 'F') {
                HBRUSH food_brush = CreateSolidBrush(RGB(240, 82, 82));
                HGDIOBJ previous = SelectObject(memory_dc, food_brush);
                int margin = cell_size / 5;
                Ellipse(memory_dc, cell.left + margin, cell.top + margin,
                        cell.right - margin + 1, cell.bottom - margin + 1);
                SelectObject(memory_dc, previous);
                DeleteObject(food_brush);
            } else if (value == 'H' && cell_size >= 10) {
                HBRUSH eye = CreateSolidBrush(RGB(20, 28, 30));
                RECT left_eye = {cell.left + cell_size / 4, cell.top + cell_size / 4,
                                 cell.left + cell_size / 4 + 2, cell.top + cell_size / 4 + 2};
                RECT right_eye = {cell.right - cell_size / 4 - 2, cell.top + cell_size / 4,
                                  cell.right - cell_size / 4, cell.top + cell_size / 4 + 2};
                FillRect(memory_dc, &left_eye, eye);
                FillRect(memory_dc, &right_eye, eye);
                DeleteObject(eye);
            }
        }
    }

    if (!app.running) {
        RECT overlay = {board_left + cell_size * 3, board_top + cell_size * 8,
                        board_left + cell_size * 17, board_top + cell_size * 12};
        HBRUSH panel = CreateSolidBrush(RGB(20, 24, 30));
        const char *message = app.won ? "YOU WIN!  Press R" : "GAME OVER  Press R";
        FillRect(memory_dc, &overlay, panel);
        DeleteObject(panel);
        SetTextColor(memory_dc, app.won ? RGB(86, 224, 135) : RGB(240, 100, 100));
        SelectObject(memory_dc, title_font);
        DrawTextA(memory_dc, message, -1, &overlay,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    BitBlt(window_dc, 0, 0, client.right, client.bottom,
           memory_dc, 0, 0, SRCCOPY);
    SelectObject(memory_dc, old_font);
    DeleteObject(font);
    DeleteObject(title_font);
    SelectObject(memory_dc, old_bitmap);
    DeleteObject(bitmap);
    DeleteDC(memory_dc);
    EndPaint(hwnd, &ps);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM w_param, LPARAM l_param)
{
    switch (message) {
    case WM_CREATE:
        new_game(hwnd);
        return 0;
    case WM_KEYDOWN:
        if (w_param == VK_ESCAPE) {
            DestroyWindow(hwnd);
            return 0;
        }
        if (w_param == 'R') {
            new_game(hwnd);
            return 0;
        }
        if (app.running) {
            SnakeDirection next;
            int recognized = 1;
            switch (w_param) {
            case 'W': next = SNAKE_UP; break;
            case 'D': next = SNAKE_RIGHT; break;
            case 'S': next = SNAKE_DOWN; break;
            case 'A': next = SNAKE_LEFT; break;
            default: recognized = 0; next = app.pending_direction; break;
            }
            if (recognized) {
                if (snake_is_opposite(app.game.direction, next)) {
                    stop_game(hwnd, 0);
                } else {
                    app.pending_direction = next;
                }
            }
        }
        return 0;
    case WM_TIMER:
        if (w_param == GAME_TIMER_ID && app.running) {
            SnakeStepResult result = snake_step(&app.game, app.pending_direction);
            if (result.collision != SNAKE_COLLISION_NONE) {
                stop_game(hwnd, 0);
            } else if (result.ate_food && !place_random_food(&app.game)) {
                stop_game(hwnd, 1);
            } else {
                InvalidateRect(hwnd, NULL, FALSE);
            }
        }
        return 0;
    case WM_PAINT:
        paint_game(hwnd);
        return 0;
    case WM_SIZE:
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_DESTROY:
        KillTimer(hwnd, GAME_TIMER_ID);
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcA(hwnd, message, w_param, l_param);
    }
}

static int parse_growth_interval(const char *command_line, int *value)
{
    char *end;
    long parsed;
    if (command_line == NULL || *command_line == '\0') {
        *value = DEFAULT_GROWTH_INTERVAL;
        return 1;
    }
    parsed = strtol(command_line, &end, 10);
    while (*end == ' ' || *end == '\t') {
        ++end;
    }
    if (*end != '\0' || parsed <= 0 || parsed > 1000000) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous,
                   LPSTR command_line, int show_command)
{
    WNDCLASSEXA window_class;
    HWND hwnd;
    MSG message;

    (void)previous;
    if (!parse_growth_interval(command_line, &app.growth_interval)) {
        MessageBoxA(NULL, "N must be a positive integer, for example: snake_gui.exe 5",
                    "Invalid parameter", MB_OK | MB_ICONERROR);
        return 1;
    }
    srand((unsigned int)time(NULL));

    memset(&window_class, 0, sizeof(window_class));
    window_class.cbSize = sizeof(window_class);
    window_class.style = CS_HREDRAW | CS_VREDRAW;
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hCursor = LoadCursor(NULL, IDC_ARROW);
    window_class.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    window_class.hbrBackground = NULL;
    window_class.lpszClassName = WINDOW_CLASS_NAME;
    if (!RegisterClassExA(&window_class)) {
        return 1;
    }

    hwnd = CreateWindowExA(0, WINDOW_CLASS_NAME, "C Language Snake - Win32 GDI",
                           WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           760, 830, NULL, NULL, instance, NULL);
    if (hwnd == NULL) {
        return 1;
    }
    ShowWindow(hwnd, show_command);
    UpdateWindow(hwnd);

    while (GetMessageA(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    return (int)message.wParam;
}
