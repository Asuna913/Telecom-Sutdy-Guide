#include <stdio.h>
#include <stdlib.h>

typedef int ElemType;

// LNode 表示结点，LinkList 表示指向结点的指针。
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

// 创建结点，并检查内存是否分配成功。
LNode *CreateNode(ElemType value) {
    LNode *node = malloc(sizeof *node);
    if (node != NULL) {
        node->data = value;
        node->next = NULL;
    }
    return node;
}

// 按值查找：返回第一个值等于 e 的结点，找不到则返回 NULL。
// L 必须指向有效的头结点；头结点不存放有效数据。
LNode *LocateElem(LinkList L, ElemType e) {
    LNode *p = L->next; // 跳过头结点，从第一个数据结点开始查找。
    while (p != NULL && p->data != e) {
        p = p->next; // 当前结点不匹配，继续检查下一个结点。
    }
    return p;
}

// 打印链表中的所有数据结点。
void PrintList(LinkList L) {
    LNode *p = L->next;
    printf("Head -> ");
    while (p != NULL) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

// 释放整条链表，包括头结点。
void DestroyList(LinkList L) {
    while (L != NULL) {
        LNode *next = L->next;
        free(L);
        L = next;
    }
}

int main(void) {
    ElemType values[] = {10, 20, 30, 40};
    ElemType targets[] = {10, 30, 40, 99};
    LinkList L = CreateNode(0);
    LNode *tail;
    size_t i;

    if (L == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    // 尾插法建表：每次将新结点接在当前尾结点之后。
    tail = L;
    for (i = 0; i < sizeof values / sizeof values[0]; ++i) {
        LNode *node = CreateNode(values[i]);
        if (node == NULL) {
            fprintf(stderr, "Memory allocation failed.\n");
            DestroyList(L);
            return EXIT_FAILURE;
        }
        tail->next = node;
        tail = node;
    }

    PrintList(L);

    // 演示查找首结点、中间结点、尾结点和不存在的值。
    for (i = 0; i < sizeof targets / sizeof targets[0]; ++i) {
        LNode *result = LocateElem(L, targets[i]);
        if (result != NULL) {
            printf("Find %d: found, data = %d\n", targets[i], result->data);
        } else {
            printf("Find %d: not found (NULL)\n", targets[i]);
        }
    }

    DestroyList(L);
    return EXIT_SUCCESS;
}
