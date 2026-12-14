#include <stdio.h>
#include <stdbool.h>

#define MaxSize 1000

/**
 * 判断严格递增整数数组 A[1..N] 中是否存在下标 i 使得 A[i] == i
 * 时间复杂度：O(log N)
 * 空间复杂度：O(1)
 */
bool HasFixedPoint(int A[], int N) {
    int low = 1;
    int high = N;

    while (low <= high) {
        int mid = low + (high - low) / 2; // 取中间下标，防止溢出

        if (A[mid] == mid) {
            return true;   // 找到满足 A[i] == i 的位置
        } else if (A[mid] < mid) {
            low = mid + 1; // 左侧均满足 A[k] < k，舍弃左半区间
        } else {
            high = mid - 1; // 右侧均满足 A[k] > k，舍弃右半区间
        }
    }

    return false; // 查找结束，不存在满足条件的 i
}

int main() {
    int A[MaxSize + 1]; // 使用下标 1..N，对应题目中的 A1 < A2 < ... < AN
    int N;

    // 1. 读入数组长度 N
    if (scanf("%d", &N) != 1 || N < 1 || N > MaxSize) {
        printf("Error\n");
        return 0;
    }

    // 2. 依次读入 N 个严格递增的整数，存入 A[1..N]
    for (int i = 1; i <= N; i++) {
        scanf("%d", &A[i]);
    }

    // 3. 调用二分查找并输出结果
    if (HasFixedPoint(A, N)) {
        printf("Yes\n");
    } else {
        printf("No\n");
    }

    return 0;
}
