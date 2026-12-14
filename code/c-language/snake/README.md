# C 语言贪吃蛇作业

本目录包含两个版本，并共用同一套移动、碰撞、增长和记分规则：

- `snake_oj.exe`：交互式 OJ 自动决策程序。
- `snake_gui.exe`：不依赖第三方库的 Win32 GDI 单人图形版。

## 1. 规则

地图固定为 20 行 × 20 列：

| 字符 | 含义 |
|---|---|
| `#` | 墙，不可穿越 |
| `.` | 空地 |
| `H` | 蛇头 |
| `B` | 蛇身 |
| `F` | 食物 |
| `O` | 障碍物 |

- 初始蛇长为 3，方向向上，分数为 0。
- `W/A/S/D` 分别表示上、左、下、右。
- 碰墙、越界、碰障碍物、碰自身或直接反向时游戏结束。
- 吃一个食物得 10 分并增长一节。
- 第 `N、2N、3N……` 次成功移动也增长一节；第一次移动编号为 1。
- 若吃食物与第 N 次移动发生在同一回合，只增长一节。
- 不增长时，蛇头可以进入本回合即将腾空的旧尾格；增长时旧尾格不会腾空。

## 2. 编译

需要 64 位 MinGW GCC，并确保 `gcc` 已加入 `PATH`。在 Windows 命令提示符进入本目录后执行：

```bat
build.bat
```

生成文件：

```text
build\snake_oj.exe
build\snake_gui.exe
build\test_snake.exe
```

也可直接编译：

```bat
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src\snake_core.c src\snake_ai.c src\oj_bot.c -o build\snake_oj.exe
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src\snake_core.c src\win_game.c -o build\snake_gui.exe -mwindows -lgdi32 -luser32
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic -Isrc src\snake_core.c src\snake_ai.c tests\test_snake.c -o build\test_snake.exe
```

> 如果 Windows 显示“应用程序设计器检测到程序已损坏”，通常是 Windows 预览版系统与当前 MinGW 运行时的兼容问题，而不是源代码编译错误。可换用课程机的 MinGW/Visual Studio 环境重新构建。

## 3. OJ 版

### 输入与交互

程序先读取：

1. 20 行地图，每行恰好 20 个字符；
2. 第 21 行正整数 `N`。

随后每回合严格输出两行：

```text
方向字符
移动前分数
```

程序在输出后立即调用 `fflush(stdout)`，再读取裁判给出的两个整数：

- `20 20`：本回合正常，继续；
- `0 < row < 19` 且 `0 < col < 19`：在零基坐标 `(row, col)` 生成新食物；
- `100 100`：刚才的移动发生碰撞。

收到 `100 100` 后，程序恢复该回合移动前的完整快照，输出 20 行碰撞前地图和第 21 行碰撞前分数，然后立即退出。

OJ 的标准输出不能增加任何提示语、标签或调试信息；程序错误信息只写入 `stderr`。

### 自动策略

AI 会：

1. 排除反向和立即碰撞的移动；
2. 使用 BFS 寻找食物；
3. 在本地逐步重放候选路线，纳入蛇身移动及每 N 步增长；
4. 吃到食物后检查头尾连通、可活动区域和后续出口；
5. 不存在安全吃食路线时，选择活动空间更大且更容易追到尾部的生存移动。

策略完全确定，不使用随机数，便于复现。

## 4. 图形版

双击：

```text
build\snake_gui.exe
```

默认每 5 次移动增长一节。也可以在命令行指定 N，例如：

```bat
build\snake_gui.exe 8
```

控制方式：

- `W/A/S/D`：移动；
- `R`：重新开始；
- `Esc`：退出。

每局自动生成：

- 20×20 地图和外圈墙；
- 初始长度为 3、朝上的蛇；
- 恰好 10 个内部障碍物；
- 一个可到达的食物。

图形版按照作业题意，直接输入当前方向的反方向会立即结束游戏。绘制采用 GDI 双缓冲，窗口可以缩放。

## 5. 测试

先运行 C 单元测试：

```bat
build\test_snake.exe
```

测试覆盖地图解析、普通移动、所有碰撞、反向、食物记分、周期增长、双增长合并、尾格规则、碰撞原子性、地图输出和 AI 基本行为。

再运行独立 Python 模拟裁判：

```bat
python tests\mock_judge.py build\snake_oj.exe
```

模拟裁判会校验：

- 每回合能及时读到两行输出（验证 `fflush`）；
- 方向字符合法且不反向；
- 输出的是移动前得分；
- 食物、得分和增长保持同步；
- 同回合两个增长原因只增长一次；
- 收到 `100 100` 后输出的确实是碰撞前地图与分数。

## 6. 源码分工建议（图形版三人小组）

- 成员 1：`snake_core.c/.h`，负责规则和数据结构；
- 成员 2：`win_game.c` 中的键盘、计时器和游戏状态；
- 成员 3：`win_game.c` 中的 GDI 绘制、界面和测试记录。

合并前统一通过 `build.bat` 和 `build\test_snake.exe`。
