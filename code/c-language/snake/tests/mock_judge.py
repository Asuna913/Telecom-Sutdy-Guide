#!/usr/bin/env python3
"""OJ 协议模拟器：验证输出格式、移动前得分和碰撞前终局快照。"""

from __future__ import annotations

import argparse
import queue
import subprocess
import sys
import threading
from pathlib import Path

ROWS = COLS = 20
DELTAS = {"W": (-1, 0), "D": (0, 1), "S": (1, 0), "A": (0, -1)}
OPPOSITE = {"W": "S", "S": "W", "A": "D", "D": "A"}


def make_fixture() -> list[list[str]]:
    board = [["." for _ in range(COLS)] for _ in range(ROWS)]
    for row in range(ROWS):
        board[row][0] = board[row][COLS - 1] = "#"
    for col in range(COLS):
        board[0][col] = board[ROWS - 1][col] = "#"

    board[3][10] = "H"
    board[4][10] = "B"
    board[5][10] = "B"
    board[2][10] = "F"
    obstacles = [
        (3, 9), (3, 11), (2, 9), (2, 11), (1, 9), (1, 11),
        (15, 3), (15, 6), (15, 12), (15, 15),
    ]
    for row, col in obstacles:
        board[row][col] = "O"
    return board


def parse_body(board: list[list[str]]) -> list[tuple[int, int]]:
    head = next((r, c) for r in range(ROWS) for c in range(COLS)
                if board[r][c] == "H")
    bodies = [(r, c) for r in range(ROWS) for c in range(COLS)
              if board[r][c] == "B"]
    for neck in bodies:
        tail = bodies[1] if neck == bodies[0] else bodies[0]
        if (abs(head[0] - neck[0]) + abs(head[1] - neck[1]) == 1 and
                abs(neck[0] - tail[0]) + abs(neck[1] - tail[1]) == 1):
            return [head, neck, tail]
    raise AssertionError("fixture snake is disconnected")


def render(terrain: list[list[str]], body: list[tuple[int, int]]) -> list[str]:
    result = [row[:] for row in terrain]
    for row, col in body[1:]:
        result[row][col] = "B"
    result[body[0][0]][body[0][1]] = "H"
    return ["".join(row) for row in result]


class LineReader:
    def __init__(self, stream) -> None:
        self.lines: queue.Queue[str | None] = queue.Queue()

        def copy_lines() -> None:
            for line in iter(stream.readline, ""):
                self.lines.put(line)
            self.lines.put(None)

        threading.Thread(target=copy_lines, daemon=True).start()

    def read(self, timeout: float = 2.0) -> str:
        try:
            line = self.lines.get(timeout=timeout)
        except queue.Empty as exc:
            raise AssertionError("读取 OJ 输出超时；可能遗漏 fflush(stdout)") from exc
        if line is None:
            raise AssertionError("OJ 程序提前结束")
        return line.rstrip("\r\n")


def run_mock(executable: Path) -> None:
    initial = make_fixture()
    terrain = [row[:] for row in initial]
    body = parse_body(initial)
    for row, col in body:
        terrain[row][col] = "."

    growth_interval = 1
    score = 0
    move_count = 0
    direction = "W"
    process = subprocess.Popen(
        [str(executable)],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        bufsize=1,
    )
    assert process.stdin is not None
    assert process.stdout is not None
    assert process.stderr is not None
    output = LineReader(process.stdout)

    try:
        process.stdin.write("\n".join("".join(row) for row in initial))
        process.stdin.write(f"\n{growth_interval}\n")
        process.stdin.flush()

        turns = 0
        while True:
            before_terrain = [row[:] for row in terrain]
            before_body = body[:]
            before_score = score

            command = output.read()
            reported_score = output.read()
            assert command in DELTAS, f"非法方向输出：{command!r}"
            assert command != OPPOSITE[direction], "蛇直接反向"
            assert reported_score == str(before_score), (
                f"应输出移动前得分 {before_score}，实际为 {reported_score!r}"
            )

            dr, dc = DELTAS[command]
            new_head = (body[0][0] + dr, body[0][1] + dc)
            ate = terrain[new_head[0]][new_head[1]] == "F"
            grow = ate or (move_count + 1) % growth_interval == 0
            collision = (
                not (0 <= new_head[0] < ROWS and 0 <= new_head[1] < COLS)
                or terrain[new_head[0]][new_head[1]] in "#O"
                or (new_head in (body if grow else body[:-1]))
            )

            if collision:
                process.stdin.write("100 100\n")
                process.stdin.flush()
                final_rows = [output.read() for _ in range(ROWS)]
                final_score = output.read()
                assert final_rows == render(before_terrain, before_body), (
                    "100 100 后输出的不是碰撞前地图"
                )
                assert final_score == str(before_score), "终局分数不是碰撞前分数"
                break

            body = [new_head] + (body if grow else body[:-1])
            move_count += 1
            direction = command
            if ate:
                terrain[new_head[0]][new_head[1]] = "."
                score += 10
                assert len(body) == len(before_body) + 1, "同回合双增长未合并"
                terrain[10][10] = "F"
                process.stdin.write("10 10\n")
            else:
                process.stdin.write("20 20\n")
            process.stdin.flush()
            turns += 1
            assert turns < 10, "强制碰撞场景未在预期回合内结束"

        process.stdin.close()
        return_code = process.wait(timeout=2)
        stderr = process.stderr.read()
        assert return_code == 0, f"OJ 返回码 {return_code}，stderr={stderr!r}"
        assert score == 10, "测试场景应恰好吃到一个食物"
        assert move_count == 2, "测试场景应在两步成功移动后碰墙"
        print("Mock judge passed: flush, pre-move score, growth, food and rollback verified.")
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("executable", nargs="?", default="build/snake_oj.exe")
    args = parser.parse_args()
    executable = Path(args.executable).resolve()
    if not executable.is_file():
        parser.error(f"找不到 OJ 可执行文件：{executable}")
    try:
        run_mock(executable)
    except AssertionError as exc:
        print(f"Mock judge failed: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
