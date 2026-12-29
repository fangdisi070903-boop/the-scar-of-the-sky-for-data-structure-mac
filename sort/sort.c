#include "sort.h"
#include <stdlib.h>

/* 排序与稳定分组。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 08 听天由命。Fisher–Yates 洗牌：从右向左，每轮取一次 rand()。 */
void shuffle(int arr[], int n) {
    if (arr == NULL || n <= 1) {
        return;
    }

    for (int count = n; count > 1; count--) {
        int index = rand() % count; /* 剩余 count 个位置中选一支签 */
        int temp = arr[index];
        arr[index] = arr[count - 1];
        arr[count - 1] = temp;
    }
}

/* 13 谁在前面 */
int draw_order(const int y[], int n, int order[]) {
    return -2;
}
