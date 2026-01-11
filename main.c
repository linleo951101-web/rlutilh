#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "rlutil.h"

#define ROW 12
#define COL 25
#define WALL_RATE 30   // 牆壁生成機率 (%)

char maze[ROW][COL + 1];
int px, py;
int steps = 0;
time_t startTime;

/* 產生隨機迷宮 */
void generateMaze() {
    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {

            // 外圍固定牆壁
            if (y == 0 || y == ROW - 1 || x == 0 || x == COL - 1) {
                maze[y][x] = '#';
            }
            // 起點
            else if (x == 1 && y == 1) {
                maze[y][x] = '@';
                px = x;
                py = y;
            }
            // 終點
            else if (x == COL - 2 && y == ROW - 2) {
                maze[y][x] = 'E';
            }
            // 中間隨機牆或路
            else {
                maze[y][x] = (rand() % 100 < WALL_RATE) ? '#' : ' ';
            }
        }
        maze[y][COL] = '\0';
    }

    /* 保證至少有一條通路 */
    for (int x = 1; x < COL - 1; x++)
        maze[1][x] = ' ';
    for (int y = 1; y < ROW - 1; y++)
        maze[y][COL - 2] = ' ';

    maze[1][1] = '@';
    maze[ROW - 2][COL - 2] = 'E';
}

/* 繪製迷宮 */
void drawMaze() {
    cls();
    for (int y = 0; y < ROW; y++) {
        for (int x = 0; x < COL; x++) {
            char c = maze[y][x];
            if (c == '#') setColor(WHITE);
            else if (c == '@') setColor(GREEN);
            else if (c == 'E') setColor(YELLOW);
            else setColor(GREY);
            putchar(c);
        }
        putchar('\n');
    }

    setColor(CYAN);
    printf("\n步數：%d", steps);
    printf("\n操作：↑↓←→ 或 W A S D\n");
}

/* 玩家移動 */
int movePlayer(int dx, int dy) {
    int nx = px + dx;
    int ny = py + dy;

    // 撞牆
    if (maze[ny][nx] == '#') return 0;

    // 到達終點
    if (maze[ny][nx] == 'E') {
        cls();
        setColor(GREEN);
        printf("🎉 恭喜到達終點，遊戲結束！\n");
        printf("總步數：%d\n", steps + 1);
        printf("花費時間：%ld 秒\n", time(NULL) - startTime);
        return 1;
    }

    // 正常移動
    maze[py][px] = ' ';
    px = nx;
    py = ny;
    maze[py][px] = '@';
    steps++;
    return 0;
}

int main() {
    int key;

    hidecursor();
    srand(time(NULL));     // ⭐ 亂數種子只呼叫一次
    generateMaze();
    startTime = time(NULL);

    while (1) {
        drawMaze();
        key = getkey();

        if (key == KEY_UP || key == 'w' || key == 'W') {
            if (movePlayer(0, -1)) break;
        }
        else if (key == KEY_DOWN || key == 's' || key == 'S') {
            if (movePlayer(0, 1)) break;
        }
        else if (key == KEY_LEFT || key == 'a' || key == 'A') {
            if (movePlayer(-1, 0)) break;
        }
        else if (key == KEY_RIGHT || key == 'd' || key == 'D') {
            if (movePlayer(1, 0)) break;
        }
    }

    setColor(WHITE);
    return 0;
}
