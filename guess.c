#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int target, guess, attempts;
    char play_again;

    srand((unsigned)time(NULL));

    system("chcp 65001 > nul");

    printf("====== 猜数游戏 ======\n");

    do {
        target = rand() % 100 + 1;
        attempts = 0;

        printf("\n我已经想好了一个 1~100 之间的数，来猜猜看吧！\n\n");

        do {
            printf("请输入你的猜测: ");
            if (scanf("%d", &guess) != 1) {
                while (getchar() != '\n');
                printf("请输入有效的整数！\n");
                continue;
            }

            attempts++;

            if (guess > target) {
                printf("太大了！\n");
            } else if (guess < target) {
                printf("太小了！\n");
            } else {
                printf("\n恭喜你猜对了！就是 %d ！\n", target);
                printf("你一共猜了 %d 次。\n", attempts);
            }
        } while (guess != target);

        printf("\n再来一局？(y/n): ");
        scanf(" %c", &play_again);

    } while (play_again == 'y' || play_again == 'Y');

    printf("\n感谢游玩，再见！\n");
    return 0;
}
