//#define _CRT_SECURE_NO_WARNINGS
//
////#include "game.h"
////#include <stdio.h>
////void menu()
////{
////	printf( "Menu function called 1\n");
////	// Function implementation goes here
////}
////
////void game()
////{
////	char mine[ROWS][COLS] = { 0 };
////	char show[ROWS][COLS] = { 0 };
////	InitBoard(mine, ROWS, COLS, '0' );
////	InitBoard(show, ROWS, COLS, '*');
////
////	//DisplayBoard(mine, ROW, COL);
////	//DisplayBoard(show, ROW, COL);
////
////	Setmine(mine, ROW, COL);
////	DisplayBoard(show, ROW, COL);
////	DisplayBoard(mine, ROW, COL);
////
////	Findmine(mine, show, ROW, COL);
////}
////
////int main()
////{
////	int input = 0;	
////	srand((unsigned int)time(NULL));
////
////	do {
////		menu();
////		scanf("%d", &input);
////		switch (input)
////		{
////		case 1:
////
////			game();
////
////			break;
////		default:
////			printf("Invalid input\n");
////			break;
////		}
////	} while (input);
////}
//
//
//
//#define _CRT_SECURE_NO_WARNINGS
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <time.h>
//#include "game.h"
//#include "mine.h"
//
//int main(void)
//{
//    srand((unsigned int)time(NULL));
//
//    char mines[ROWS][COLS];
//    char show[ROWS][COLS];
//
//    InitBoard(mines, ROWS, COLS, '0'); // 'M' will mark mines, others stay '0'
//    InitBoard(show, ROWS, COLS, '*');  // '*' = covered, 'F' = flag, ' ' or digit = revealed
//
//    PlaceMines(mines, ROWS, COLS, MINES);
//
//    int revealed = 0;
//    int totalToReveal = ROWS * COLS - MINES;
//    bool gameOver = false;
//
//    printf("扫雷游戏\n");
//    printf("命令格式：\n");
//    printf("  o r c    打开 (open) 行 r 列 c\n");
//    printf("  f r c    标记/取消标记 (flag) 行 r 列 c\n");
//    printf("行、列从 0 开始，输入示例：o 3 4\n\n");
//
//    DisplayBoard(show, ROWS, COLS);
//
//    while (!gameOver)
//    {
//        char cmd[16];
//        int r, c;
//        printf("请输入命令：");
//        if (!fgets(cmd, sizeof(cmd), stdin))
//            break;
//
//        // parse
//        char op = 0;
//        if (sscanf(cmd, " %c %d %d", &op, &r, &c) < 3)
//        {
//            printf("无效输入，请按格式输入，例如：o 3 4 或 f 2 1\n");
//            continue;
//        }
//
//        if (!InBounds(ROWS, COLS, r, c))
//        {
//            printf("坐标越界，请重新输入。\n");
//            continue;
//        }
//
//        if (op == 'f' || op == 'F')
//        {
//            if (show[r][c] == '*') show[r][c] = 'F';
//            else if (show[r][c] == 'F') show[r][c] = '*';
//            else printf("该位置已经打开，不能标记。\n");
//            DisplayBoard(show, ROWS, COLS);
//            continue;
//        }
//        else if (op == 'o' || op == 'O')
//        {
//            if (show[r][c] == 'F')
//            {
//                printf("该位置被标记，先取消标记再打开。\n");
//                continue;
//            }
//            if (show[r][c] != '*')
//            {
//                printf("该位置已打开。\n");
//                continue;
//            }
//
//            if (mines[r][c] == 'M')
//            {
//                // reveal all mines and lose
//                for (int i = 0; i < ROWS; ++i)
//                    for (int j = 0; j < COLS; ++j)
//                        if (mines[i][j] == 'M') show[i][j] = 'M';
//                DisplayBoard(show, ROWS, COLS);
//                printf("踩雷了！游戏结束。\n");
//                gameOver = true;
//                break;
//            }
//            else
//            {
//                int before = 0;
//                // count already revealed cells
//                for (int i = 0; i < ROWS; ++i)
//                    for (int j = 0; j < COLS; ++j)
//                        if (show[i][j] != '*' && show[i][j] != 'F') before++;
//
//                Reveal(mines, show, ROWS, COLS, r, c);
//
//                int after = 0;
//                for (int i = 0; i < ROWS; ++i)
//                    for (int j = 0; j < COLS; ++j)
//                        if (show[i][j] != '*' && show[i][j] != 'F') after++;
//
//                revealed += (after - before);
//                DisplayBoard(show, ROWS, COLS);
//
//                // recompute revealed accurately
//                int revealed_total = 0;
//                for (int i = 0; i < ROWS; ++i)
//                    for (int j = 0; j < COLS; ++j)
//                        if (show[i][j] != '*' && show[i][j] != 'F') revealed_total++;
//
//                if (revealed_total >= totalToReveal)
//                {
//                    printf("恭喜，你赢了！\n");
//                    // show mines
//                    for (int i = 0; i < ROWS; ++i)
//                        for (int j = 0; j < COLS; ++j)
//                            if (mines[i][j] == 'M') show[i][j] = 'M';
//                    DisplayBoard(show, ROWS, COLS);
//                    gameOver = true;
//                    break;
//                }
//            }
//        }
//        else
//        {
//            printf("未知命令，使用 o 或 f。\n");
//        }
//    }
//
//    return 0;
//}