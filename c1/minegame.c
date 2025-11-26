
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "mine.h"

/*
 控制台鼠标说明：
 - 左键打开格子，右键标记/取消标记（F）。
 - 按 ESC 退出；按 N 重置新局。
 - 注意：映射依赖于 DisplayBoard 的字符布局（左侧边距和每格字符宽）。
*/

#define LEFT_MARGIN 3   // DisplayBoard 左侧字符数（例如 "%2d|": 3 字符）
#define CELL_WIDTH 3    // 每个格子占的字符宽度（DisplayBoard 中 " %c " 为 3）
#define HEADER_LINES 2  // 在第一行数据前的行数（列号行 + 分隔线）

static char mines_local[ROWS][COLS];
static char show_local[ROWS][COLS];
static bool gameOver = false;

static HANDLE hStdin = NULL;
static HANDLE hStdout = NULL;

void InitGameConsole()
{
    srand((unsigned)time(NULL));
    InitBoard(mines_local, ROWS, COLS, '0');
    InitBoard(show_local, ROWS, COLS, '*');
    PlaceMines(mines_local, ROWS, COLS, MINES);
    gameOver = false;
}

void RevealAllMinesConsole()
{
    for (int i = 0; i < ROWS; ++i)
        for (int j = 0; j < COLS; ++j)
            if (mines_local[i][j] == 'M') show_local[i][j] = 'M';
}

void RefreshDisplay()
{
    // 把光标移到顶端，重绘（覆盖旧内容）
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(hStdout, pos);
    DisplayBoard(show_local, ROWS, COLS);

    // 在棋盘下面打印提示（确保覆盖旧文本）
    int infoY = HEADER_LINES + ROWS + 2;
    COORD infoPos = { 0, (SHORT)infoY };
    SetConsoleCursorPosition(hStdout, infoPos);
    printf("左键打开，右键标记/取消标记。按 N 新局，ESC 退出。\n");
    // 将光标移动到输入安全行，避免干扰显示
    COORD move = { 0, (SHORT)(infoY + 2) };
    SetConsoleCursorPosition(hStdout, move);
}

int MapMouseToCell(int mx, int my, int* outRow, int* outCol)
{
    // mx,my 为控制台字符坐标（从 0 开始）
    int col = (mx - LEFT_MARGIN) / CELL_WIDTH;
    int row = my - HEADER_LINES;
    if (!InBounds(ROWS, COLS, row, col)) return 0;
    *outRow = row;
    *outCol = col;
    return 1;
}

int main(void)
{
    hStdin = GetStdHandle(STD_INPUT_HANDLE);
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdin == INVALID_HANDLE_VALUE || hStdout == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "无法获取控制台句柄。\n");
        return 1;
    }

    // 启用鼠标输入，同时禁用快速编辑模式以接收鼠标事件
    DWORD prevMode = 0;
    if (!GetConsoleMode(hStdin, &prevMode)) {
        fprintf(stderr, "GetConsoleMode 失败\n");
        return 1;
    }
    DWORD newMode = prevMode;
    newMode &= ~ENABLE_QUICK_EDIT_MODE; // 禁用快速编辑，防止鼠标选中阻塞
    newMode |= ENABLE_MOUSE_INPUT;
    newMode |= ENABLE_EXTENDED_FLAGS; // 必须设置以变更快速编辑
    if (!SetConsoleMode(hStdin, newMode)) {
        fprintf(stderr, "SetConsoleMode 失败\n");
        // 仍可继续但无法接收鼠标
    }

    InitGameConsole();
    RefreshDisplay();

    // 事件循环
    INPUT_RECORD rec;
    DWORD read = 0;
    while (1)
    {
        if (!ReadConsoleInput(hStdin, &rec, 1, &read)) break;

        if (rec.EventType == MOUSE_EVENT) {
            MOUSE_EVENT_RECORD mer = rec.Event.MouseEvent;
            // 只在按钮按下（非移动、非双击）时处理：bEventFlags == 0 且 dwButtonState != 0
            if (mer.dwEventFlags == 0 && mer.dwButtonState != 0) {
                int row, col;
                if (!MapMouseToCell(mer.dwMousePosition.X, mer.dwMousePosition.Y, &row, &col)) {
                    // 点击不在棋盘范围，忽略
                    continue;
                }
                if (gameOver) continue;

                if (mer.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED) {
                    // 左键：打开
                    if (show_local[row][col] == 'F') {
                        // 标记不能打开
                    }
                    else if (mines_local[row][col] == 'M') {
                        RevealAllMinesConsole();
                        gameOver = true;
                    }
                    else {
                        Reveal(mines_local, show_local, ROWS, COLS, row, col);
                    }
                    RefreshDisplay();
                }
                else if (mer.dwButtonState & RIGHTMOST_BUTTON_PRESSED) {
                    // 右键：标记/取消标记，仅对未打开的格子有效
                    if (show_local[row][col] == '*') show_local[row][col] = 'F';
                    else if (show_local[row][col] == 'F') show_local[row][col] = '*';
                    RefreshDisplay();
                }
            }
        }
        else if (rec.EventType == KEY_EVENT) {
            KEY_EVENT_RECORD ker = rec.Event.KeyEvent;
            if (ker.bKeyDown) {
                if (ker.wVirtualKeyCode == VK_ESCAPE) break;
                if (ker.uChar.AsciiChar == 'n' || ker.uChar.AsciiChar == 'N') {
                    InitGameConsole();
                    RefreshDisplay();
                }
            }
        }
    }

    // 恢复控制台模式
    SetConsoleMode(hStdin, prevMode);
    return 0;
}