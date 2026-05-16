#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 40

// 设置控制台颜色
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// 隐藏光标
void hideCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// 移动到控制台原点
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 判断点是否在心形内
int isInHeart(float x, float y, float scale) 
{
    float hx = (x - WIDTH / 2.0f) / scale;
    float hy = (y - HEIGHT / 2.0f) / scale;

    float x2 = hx * hx;
    float y2 = hy * hy;
    float y3 = hy * hy * hy;

    // 心形公式: (x^2 + y^2 - 1)^3 - x^2 * y^3 <= 0
    float val = (x2 + y2 - 1) * (x2 + y2 - 1) * (x2 + y2 - 1) - x2 * y3;
    return val <= 0;
}

// 生成随机闪烁星星的位置
void initSparkles(int sparkles[][3], int count) {
    for (int i = 0; i < count; i++) {
        sparkles[i][0] = rand() % WIDTH;
        sparkles[i][1] = rand() % HEIGHT;
        sparkles[i][2] = rand() % 4 + 1; // 亮度 1-4
    }
}

int main() {
    srand((unsigned)time(NULL));

    // 设置控制台为 UTF-8
    SetConsoleOutputCP(CP_UTF8);

    hideCursor();

    // 心形字符，从密到疏
    char chars[] = {'@', '#', '8', '&', 'o', ':', '*', '.', ' '};
    int numChars = sizeof(chars) / sizeof(chars[0]);

    // 闪烁星星
    int sparkleCount = 30;
    int sparkles[30][3];
    initSparkles(sparkles, sparkleCount);

    // 颜色数组 (红色系)
    int heartColors[] = {12, 12, 12, 13, 13, 14, 10, 11, 9, 15};
    int numColors = sizeof(heartColors) / sizeof(heartColors[0]);

    float scale = 14.0f;
    float beatPhase = 0;
    int frame = 0;

    system("cls");

    while (1) {
        // 心跳动画：缩放和颜色变化
        beatPhase += 0.08f;
        float beat = sin(beatPhase);

        // 心跳节奏: 快速收缩 + 缓慢恢复
        float heartBeat;
        if (beat > 0.7f) {
            heartBeat = 1.0f + 0.15f * sin(beatPhase * 4);
        } else {
            heartBeat = 1.0f + 0.04f * sin(beatPhase * 1.5f);
        }

        float currentScale = scale * heartBeat;
        int colorIdx = (int)((beat + 1) * 0.5f * (numColors - 1));
        if (colorIdx >= numColors) colorIdx = numColors - 1;

        // 绘制
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (isInHeart((float)x, (float)y, currentScale)) {
                    // 计算到心形中心的距离，用于渐变效果
                    float dx = (x - WIDTH / 2.0f) / currentScale;
                    float dy = (y - HEIGHT / 2.0f) / currentScale;
                    float dist = sqrt(dx * dx + dy * dy) / 1.5f;

                    int charIdx = (int)(dist * (numChars - 1));
                    if (charIdx >= numChars - 1) charIdx = numChars - 2;
                    if (charIdx < 0) charIdx = 0;

                    // 随机微光闪烁
                    if (rand() % 30 == 0) {
                        setColor(15); // 白色闪烁
                        putchar('*');
                    } else {
                        setColor(heartColors[colorIdx]);
                        putchar(chars[charIdx]);
                    }
                } else {
                    // 检查是否有星星在这里
                    int isSparkle = 0;
                    for (int s = 0; s < sparkleCount; s++) {
                        if (sparkles[s][0] == x && sparkles[s][1] == y && rand() % sparkles[s][2] == 0) {
                            isSparkle = 1;
                            break;
                        }
                    }

                    if (isSparkle) {
                        int bright = rand() % 7 + 1;
                        setColor(bright == 7 ? 15 : bright == 1 ? 8 : bright);
                        putchar('.');
                    } else {
                        putchar(' ');
                    }
                }
            }
            putchar('\n');
        }

        // 底部文字
        setColor(13);
        printf("\n\t\t  ♡  I Love You  ♡\n");

        // 画面保持一小段时间
        Sleep(60);

        // 光标回到顶部重新绘制
        gotoxy(0, 0);

        // 重置星星
        if (frame % 10 == 0) {
            initSparkles(sparkles, sparkleCount);
        }
        frame++;
    }

    return 0;
}
