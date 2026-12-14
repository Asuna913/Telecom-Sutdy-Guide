#include <stdio.h>

#define MaxSize 100   // 顺序表的最大容量
typedef int ElemType; // 元素类型别名

// 定义静态顺序表结构体
typedef struct {
    ElemType data[MaxSize]; // 存放元素的数组
    int length;             // 当前顺序表长度
} SqList;

// 顺序表按值查找：查找第一个等于 e 的元素
// 找到则返回其位序（从 1 开始），找不到返回 0
int LocateElem(SqList L, ElemType e) {
    for (int i = 0; i < L.length; i++) {
        if (L.data[i] == e) {
            return i + 1; // 数组下标 i 对应的位序是 i + 1
        }
    }
    return 0; // 遍历完仍未找到，返回 0
}

int main() {
    SqList L;
    int n;
    ElemType e;

    // 1. 读入初始长度 n
    if (scanf("%d", &n) != 1 || n < 1 || n > MaxSize) {
        printf("Error\n");
        return 0;
    }
    L.length = n;

    // 2. 依次读入 n 个元素存入顺序表
    for (int i = 0; i < n; i++) {
        scanf("%d", &L.data[i]);
    }

    // 3. 读入要查找的值 e
    scanf("%d", &e);

    // 4. 调用按值查找函数并输出结果
    int pos = LocateElem(L, e);
    if (pos != 0) {
        printf("%d\n", pos);
    } else {
        printf("Not Found\n");
    }

    return 0;
}
