//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//#include "game.h"
//
////void InitBoard(char board[ROWS][COLS], int rows, int cols, char set)
////{
////	int i = 0;
////	int j = 0;
////	for (i = 0; i < rows; i++)
////	{
////		for (j = 0; j < cols; j++)
////		{
////			board[i][j] = set;
////		}
////	}
////};
//
//void DisplayBoard(char board[ROWS][COLS], int row, int col)
//{
//	int i = 0;
//	int j = 0;
//	printf(" **************** \n");
//	for (i = 0; i <= col; i++)
//	{
//		printf("%d ", i);
//	}printf("\n");
//	for (i = 1; i <= row; i++)
//	{
//		printf("%d ", i);
//		for (j = 1; j <= col; j++)
//		{
//			printf("%c ", board[i][j]);
//		}
//		printf("\n");
//	}
//
//}
//
//void Setmine(char board[ROWS][COLS], int row, int col)
//{
//	int count = EASY_COUNT;
//	
//	while (count)
//	{
//		int x = rand() % row + 1;
//		int y = rand() % col + 1;
//		if (board[x][y] != '1')
//		{
//			board[x][y] = '1';
//			count--;
//		}
//	}
//}
//
//void Findmine(char mine[ROWS][COLS], char show[ROWS][COLS], int row, int col)
//{
//	int x = 0;
//	int y = 0;
//	int win = 0;
//
//	scanf("%d %d", &x, &y);
//	if (x<1 || x>row || y<1 || y>col)
//	{
//		printf("Invalid coordinates, please re-enter!\n");
//		Findmine(mine, show, row, col);
//	}
//	else
//	{
//		if (mine[x][y] == '1')
//		{
//			printf("Game over!\n");
//			DisplayBoard(mine, row, col);
//		}
//		else
//		{
//			int count = get_mine_count(mine, x, y);
//			if (count==0)
//			{
//				//show[x][y] = '0';
//				zeros(mine,show,x,y);
//				//zeros1(mine, show, x, y);
//			}
//			else
//			show[x][y] = '0'+count;
//			DisplayBoard(show, row, col);
//
//
//			win++;
//			if (win == row * col - EASY_COUNT)
//			{
//				printf("You win!\n");
//				DisplayBoard(mine, row, col);
//			}
//			else
//			{
//				Findmine(mine, show, row, col);
//			}
//		}
//	}
//}
//
//int get_mine_count(char board[ROWS][COLS], int x, int y)
//{
//	return (board[x - 1][y] + board[x - 1][y - 1] + board[x - 1][y + 1] + board[x][y - 1] + board[x][y + 1] + board[x + 1][y - 1] + board[x + 1][y] + board[x + 1][y + 1] - 8 * '0');
//}
//
//void zeros(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y)
//{
//	int count = 0;
//	int count1 = 0;
//	int y1 = y;
//	int x1 = x;
//	int i = 0;
//	int j = 0;
//	for (i = 0;i<=9; i++)
//	{
//		for (j = 0;j<=9; j++)
//		{
//			count = get_mine_count(mine, x1+i, y1+j);
//			if (count == 0 )
//			{
//				show[x1+i][y1+j] = '0';
//			}
//			else if (get_mine_count(mine, x1 + i, y1)!=0)
//			{
//				break;
//			}
//			else 
//				{
//				show[x1 + i][y1 + j] = '0' + count;
//				break;
//			}
//		}
//	}
//
//	
//}
//
//void zeros1(char mine[ROWS][COLS], char show[ROWS][COLS], int x, int y)
//{
//	int count = 0;
//	int count1 = 0;
//	int y1 = y;
//	int x1 = x;
//	int i = 0;
//	int j = 0;
//	for (i = 0; i <= 9; i++)
//	{
//		for (j = 0; j <= 9; j++)
//		{
//			count = get_mine_count(mine, x1 - i, y1 - j);
//			if (count == 0&&(x1-i)>1&&(y1-j)>1)
//			{
//				show[x1 - i][y1 - j] = '0';
//			}
//			else if (get_mine_count(mine, x1 - i, y1) != 0 && (x1 - i) >1 && (y1 - j) > 1)
//			{
//				break;
//			}
//			else
//			{
//				show[x1 - i][y1 - j] = '0' + count;
//				break;
//			}
//		}
//	}
//
//
//}