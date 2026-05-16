#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define SLEEP_MS(x) Sleep(x)
#else
#include <unistd.h>
#define SLEEP_MS(x) usleep((x)*1000)
#endif

#define WIDTH 80
#define HEIGHT 36

int heart[HEIGHT][WIDTH];
double glowMap[HEIGHT][WIDTH];

void init() {
    double scale_x = 26.0;
    double scale_y = 14.0;
    double aspect = 0.78;
    int cy = HEIGHT / 2 - 2;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double nx = (x - WIDTH / 2.0) / scale_x;
            double ny = (y - cy) / scale_y * aspect;
            double v = nx * nx + ny * ny - 1.0;
            heart[y][x] = (v * v * v - nx * nx * ny * ny * ny <= 0.0);

            if (heart[y][x]) {
                double dx = (x - WIDTH / 2.0) / (WIDTH / 2.0);
                double dy = (y - cy) / (HEIGHT / 2.0);
                double dist = sqrt(dx * dx + dy * dy);
                glowMap[y][x] = 1.0 - dist * 0.45;
                if (glowMap[y][x] < 0.0) glowMap[y][x] = 0.0;
            }
        }
    }
}

void cleanup() {
    printf("\033[?25h\033[0m");
}

int main() {
    atexit(cleanup);
    init();
    srand((unsigned int)time(NULL));

#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    printf("\033[?25l\033[2J");

    int frame = 0;
    while (1) {
        printf("\033[H");

        double pulse = sin(frame * 0.04) * 0.2 + 0.8;

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (heart[y][x]) {
                    double g = glowMap[y][x] * pulse;
                    g += sin(frame * 0.06 + x * 0.06 + y * 0.1) * 0.06;
                    if (g < 0.0) g = 0.0;
                    if (g > 1.0) g = 1.0;

                    int r = (int)(255 * g);
                    int gr = (int)((20 + 40 * glowMap[y][x]) * g);
                    int b = (int)((40 + 30 * glowMap[y][x]) * g);

                    if (rand() % 200 == 0) {
                        r = 255; gr = 255; b = 200;
                    }

                    printf("\033[48;2;%d;%d;%dm \033[0m", r, gr, b);
                } else {
                    putchar(' ');
                }
            }
            putchar('\n');
        }

        fflush(stdout);
        frame++;
        SLEEP_MS(60);
    }

    return 0;
}
