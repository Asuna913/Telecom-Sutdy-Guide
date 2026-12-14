#include <stdio.h>

#define MaxSize 100   // 顺序表的最大容量
typedef int ElemType; // 元素类型别名

// 定义静态顺序表结构体
typedef struct {
    ElemType data[MaxSize]; // 存放元素的数组
    int length;             // 当前顺序表长度
} SqList;

/**
 * 删除顺序表 L 中所有值为 x 的元素
 * 思路：用 k 记录不等于 x 的元素个数，遍历时将不等于 x 的元素依次前移到下标 k
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 */
void DelX(SqList *L, ElemType x) {
    int k = 0; // 记录保留下来的元素个数（同时作为写入下标）

    for (int i = 0; i < L->length; i++) {
        if (L->data[i] != x) {
            L->data[k] = L->data[i]; // 保留不等于 x 的元素
            k++;
        }
    }

    L->length = k; // 更新顺序表长度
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
    SqList L;
    int n;
    ElemType x;

    // 1. 读入初始长度 n
    if (scanf("%d", &n) != 1 || n < 1 || n > MaxSize) {
        printf("Error\n");
        return 0;
    }
    L.length = n;

    // 2. 依次读入 n 个元素
    for (int i = 0; i < n; i++) {
        scanf("%d", &L.data[i]);
    }

    // 3. 读入要删除的值 x
    scanf("%d", &x);

    // 4. 删除所有值为 x 的元素并输出结果
    DelX(&L, x);
    PrintList(L);

    return 0;
}
