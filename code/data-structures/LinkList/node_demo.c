#include <stdio.h>
#include <stdlib.h> // malloc 和 free 需要这个头文件

// 第 1 步：定义“结点”结构体
// 一个结点就像一节火车车厢，由两部分组成：
//   1. data：数据域（车厢里装的货物）
//   2. next：指针域（指向下一节车厢的挂钩，存的是下一个结点的内存地址）
typedef struct LNode {
    int data;           // 数据域
    struct LNode *next; // 指针域：指向下一个 LNode 类型的结点
} LNode;

// 辅助函数：顺着 next 从头结点开始遍历并打印整条链表
void PrintChain(LNode *head) {
    LNode *p = head; // p 是一个“游标指针”，从第一个结点出发
    while (p != NULL) {
        printf("[%d] -> ", p->data);
        p = p->next; // 关键一步：让 p 跳到下一个结点的地址
    }
    printf("NULL\n");
}

int main() {
    // 第 2 步：在内存中创建 3 个独立的结点（此时它们还没连起来）
    LNode *n1 = (LNode *)malloc(sizeof(LNode));
    LNode *n2 = (LNode *)malloc(sizeof(LNode));
    LNode *n3 = (LNode *)malloc(sizeof(LNode));

    // 给每个结点装入数据，并先把 next 设为 NULL（表示后面暂时没有结点）
    n1->data = 10; n1->next = NULL;
    n2->data = 20; n2->next = NULL;
    n3->data = 30; n3->next = NULL;

    // 第 3 步：用 next 指针把 3 个结点串起来：n1 -> n2 -> n3 -> NULL
    n1->next = n2; // n1 的挂钩指向 n2 的地址
    n2->next = n3; // n2 的挂钩指向 n3 的地址
    n3->next = NULL; // n3 是最后一个结点，后面没有结点了

    printf("=== 观察每个结点的内部结构 ===\n");
    printf("n1 自己的地址: %p | data = %d | next 存的地址: %p\n", (void *)n1, n1->data, (void *)n1->next);
    printf("n2 自己的地址: %p | data = %d | next 存的地址: %p\n", (void *)n2, n2->data, (void *)n2->next);
    printf("n3 自己的地址: %p | data = %d | next 存的地址: %p\n", (void *)n3, n3->data, (void *)n3->next);
    // 运行后你可以看到：n1->next 的值 == n2 自己的地址，n2->next 的值 == n3 自己的地址！

    // 第 4 步：从 n1 出发，顺着 next 遍历整条链表
    printf("\n=== 串起来后的链表 ===\n");
    PrintChain(n1);

    // 第 5 步：在 n1 和 n2 之间插入一个新结点 nNew(15)
    // 只需要改两条指针，完全不用像顺序表那样移动后面的元素！
    LNode *nNew = (LNode *)malloc(sizeof(LNode));
    nNew->data = 15;
    nNew->next = n2; // 先让新结点指向 n2
    n1->next = nNew; // 再让 n1 指向新结点

    printf("\n=== 在 10 和 20 之间插入 15 后 ===\n");
    PrintChain(n1);

    // 第 6 步：用完后释放 malloc 申请的内存
    free(n1);
    free(nNew);
    free(n2);
    free(n3);

    return 0;
}
