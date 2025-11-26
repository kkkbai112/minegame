
#define _CRT_SECURE_NO_WARNINGS
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include "mine.h"

void InitBoard(char board[ROWS][COLS], int rows, int cols, char set)
{
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            board[i][j] = set;
}

void DisplayBoard(char board[ROWS][COLS], int rows, int cols)
{
    // Column headers
    printf("   ");
    for (int c = 0; c < cols; ++c)
        printf("%2d ", c);
    printf("\n");

    printf("  +");
    for (int c = 0; c < cols; ++c) printf("---");
    printf("+\n");

    for (int r = 0; r < rows; ++r)
    {
        printf("%2d|", r);
        for (int c = 0; c < cols; ++c)
            printf(" %c ", board[r][c]);
        printf("|\n");
    }

    printf("  +");
    for (int c = 0; c < cols; ++c) printf("---");
    printf("+\n");
}

bool InBounds(int rows, int cols, int x, int y)
{
    return x >= 0 && x < rows && y >= 0 && y < cols;
}

void PlaceMines(char board[ROWS][COLS], int rows, int cols, int mines)
{
    int placed = 0;
    while (placed < mines)
    {
        int r = rand() % rows;
        int c = rand() % cols;
        if (board[r][c] != 'M')
        {
            board[r][c] = 'M';
            placed++;
        }
    }
}

int GetMineCount(char board[ROWS][COLS], int rows, int cols, int x, int y)
{
    int cnt = 0;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx;
            int ny = y + dy;
            if (InBounds(rows, cols, nx, ny) && board[nx][ny] == 'M') cnt++;
        }
    }
    return cnt;
}

void Reveal(char mines[ROWS][COLS], char show[ROWS][COLS], int rows, int cols, int x, int y)
{
    // If out of bounds or already revealed or flagged, do nothing
    if (!InBounds(rows, cols, x, y) || show[x][y] != '*') return;

    int cnt = GetMineCount(mines, rows, cols, x, y);
    if (cnt > 0)
    {
        show[x][y] = '0' + cnt;
        return;
    }

    // cnt == 0: reveal blank and flood-fill neighbors
    show[x][y] = ' ';
    for (int dx = -1; dx <= 1; ++dx)
        for (int dy = -1; dy <= 1; ++dy)
            if (!(dx == 0 && dy == 0))
                Reveal(mines, show, rows, cols, x + dx, y + dy);
}