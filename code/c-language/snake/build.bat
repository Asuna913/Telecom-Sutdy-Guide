@echo off
setlocal
cd /d "%~dp0"

if not exist build mkdir build

set CFLAGS=-std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc

echo [1/3] Building OJ version...
gcc %CFLAGS% src\snake_core.c src\snake_ai.c src\oj_bot.c -o build\snake_oj.exe
if errorlevel 1 goto :failed

echo [2/3] Building Win32 GDI version...
gcc %CFLAGS% src\snake_core.c src\win_game.c -o build\snake_gui.exe -mwindows -lgdi32 -luser32
if errorlevel 1 goto :failed

echo [3/3] Building tests...
gcc %CFLAGS% src\snake_core.c src\snake_ai.c tests\test_snake.c -o build\test_snake.exe
if errorlevel 1 goto :failed

echo.
echo Build completed successfully.
echo   build\snake_oj.exe
echo   build\snake_gui.exe
echo   build\test_snake.exe
exit /b 0

:failed
echo.
echo Build failed.
exit /b 1
