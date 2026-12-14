#include <stdio.h>
#include <stdbool.h> // C 语言使用 bool、true、false 需要引入这个头文件

#define MaxSize 100   // 顺序表的最大容量
typedef int ElemType; // 元素类型别名

// 定义静态顺序表结构体
typedef struct {
    ElemType data[MaxSize]; // 存放元素的数组
    int length;             // 当前顺序表长度
} SqList;

// 顺序表按位序删除（C 语言指针版，对应教材中的 ListDelete）
// 教材里的 SqList &L 在 C 语言里写成 SqList *L，访问成员用 L-> 代替 L.
// 教材里的 ElemType &e 在 C 语言里写成 ElemType *e，赋值用 *e = 代替 e =
bool ListDelete(SqList *L, int i, ElemType *e) {
    // 1. 判断位序 i 是否合法
    if (i < 1 || i > L->length)
        return false;

    // 2. 将被删除的元素赋值给 *e
    *e = L->data[i - 1];

    // 3. 将第 i 个位置后的元素依次前移
    for (int j = i; j < L->length; j++)
        L->data[j - 1] = L->data[j];

    // 4. 线性表长度减 1
    L->length--;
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
    SqList L;
    int n, i;
    ElemType e;

    // 1. 读入初始长度 n
    if (scanf("%d", &n) != 1 || n < 1 || n > MaxSize) {
        printf("Error\n");
        return 0;
    }
    L.length = n;

    // 2. 依次读入 n 个元素
    for (int k = 0; k < n; k++) {
        scanf("%d", &L.data[k]);
    }

    // 3. 读入要删除的位序 i
    scanf("%d", &i);

    // 4. 调用删除函数（C 语言传指针，调用时要加 & 取地址）
    if (ListDelete(&L, i, &e)) {
        printf("%d\n", e);
        PrintList(L);
    } else {
        printf("Error\n");
    }

    return 0;
}
