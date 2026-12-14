#include <stdio.h>
#include <stdbool.h>

#define MaxSize 200   // 顺序表的最大容量
typedef int ElemType; // 元素类型别名

// 定义静态顺序表结构体
typedef struct {
    ElemType data[MaxSize]; // 存放元素的数组
    int length;             // 当前顺序表长度
} SqList;

/**
 * 将两个递增有序顺序表 A 和 B 合并为一个新的有序顺序表 C
 * （C 语言指针版，通过 C 带回合并后的结果顺序表）
 * 时间复杂度：O(A.length + B.length)
 * 空间复杂度：O(1)（不计结果表 C 本身）
 */
bool Merge(SqList A, SqList B, SqList *C) {
    // 1. 判断合并后的长度是否超过最大容量
    if (A.length + B.length > MaxSize) {
        return false;
    }

    int i = 0; // 遍历顺序表 A 的下标
    int j = 0; // 遍历顺序表 B 的下标
    int k = 0; // 写入顺序表 C 的下标

    // 2. 两两比较 A 和 B 的当前元素，将较小的放入 C
    while (i < A.length && j < B.length) {
        if (A.data[i] <= B.data[j]) {
            C->data[k++] = A.data[i++];
        } else {
            C->data[k++] = B.data[j++];
        }
    }

    // 3. 将 A 中剩余的元素全部复制到 C 末尾（下面两个 while 最多执行一个）
    while (i < A.length) {
        C->data[k++] = A.data[i++];
    }

    // 4. 将 B 中剩余的元素全部复制到 C 末尾
    while (j < B.length) {
        C->data[k++] = B.data[j++];
    }

    // 5. 更新结果顺序表 C 的长度
    C->length = k;
    return true;
}

// 打印顺序表
void PrintList(SqList L) {
    if (L.length == 0) {
        printf("Empty\n");
        return;
    }
    for (int i = 0; i < L.length; i++) {
        if (i > 0) printf(" ");
        printf("%d", L.data[i]);
    }
    printf("\n");
}

int main() {
    SqList A, B, C;

    // 1. 读入有序顺序表 A
    scanf("%d", &A.length);
    for (int i = 0; i < A.length; i++) {
        scanf("%d", &A.data[i]);
    }

    // 2. 读入有序顺序表 B
    scanf("%d", &B.length);
    for (int i = 0; i < B.length; i++) {
        scanf("%d", &B.data[i]);
    }

    // 3. 合并 A 和 B 到 C，并输出结果
    if (Merge(A, B, &C)) {
        PrintList(C);
    } else {
        printf("Error: overflow\n");
    }

    return 0;
}
