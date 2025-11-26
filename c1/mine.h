#pragma once

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define ROWS 9
#define COLS 9
#define MINES 10

void InitBoard(char board[ROWS][COLS], int rows, int cols, char set);
void DisplayBoard(char board[ROWS][COLS], int rows, int cols);
void PlaceMines(char board[ROWS][COLS], int rows, int cols, int mines);
int GetMineCount(char board[ROWS][COLS], int rows, int cols, int x, int y);
void Reveal(char mines[ROWS][COLS], char show[ROWS][COLS], int rows, int cols, int x, int y);
bool InBounds(int rows, int cols, int x, int y);

#endif