#include <stdio.h>

#define MaxSize 1000

/**
 * 求整数数组 A[0..N-1] 的最小连续子序列和（非空）
 * 注：若允许空子序列，可将 minSum 初始值改为 0
 * 时间复杂度：O(N)
 * 空间复杂度：O(1)
 */
int MinSubsequenceSum(int A[], int N) {
    int thisSum = 0;   // 当前正在累加的子序列和
    int minSum = A[0]; // 记录目前为止找到的最小子序列和

    for (int i = 0; i < N; i++) {
        thisSum += A[i]; // 将当前元素加入当前子序列

        if (thisSum < minSum) {
            minSum = thisSum; // 更新全局最小子序列和
        }

        if (thisSum > 0) {
            thisSum = 0; // 当前和为正数，对后续求最小值无益，重置为 0
        }
    }

    return minSum;
}

int main() {
    int A[MaxSize];
    int N;

    // 1. 读入数组长度 N
    if (scanf("%d", &N) != 1 || N < 1 || N > MaxSize) {
        printf("Error\n");
        return 0;
    }

    // 2. 依次读入 N 个整数
    for (int i = 0; i < N; i++) {
        scanf("%d", &A[i]);
    }

    // 3. 计算并输出最小子序列和
    printf("%d\n", MinSubsequenceSum(A, N));

    return 0;
}
