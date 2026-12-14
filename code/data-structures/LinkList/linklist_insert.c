#include <stdio.h>
#include <stdlib.h>

typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// 带头结点的单链表：在第 i 个位置插入 x，位置从 1 开始。
// 成功返回 1，位置非法或内存分配失败返回 0。
int ListInsert(LinkList L, int i, int x) {
    LNode *p = L, *s;
    int j = 0;
    if (i < 1) return 0;

    // 找到第 i-1 个结点（头结点是第 0 个结点）。
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }
    if (p == NULL) return 0;

    s = malloc(sizeof *s);
    if (s == NULL) return 0;
    s->data = x;
    s->next = p->next; // 新结点先连接后继。
    p->next = s;       // 前驱再连接新结点。
    return 1;
}

void PrintList(LinkList L) {
    LNode *p = L->next;
    while (p != NULL) {
        printf("%d -> ", p->data);
        p = p->next;
    }
    printf("NULL\n");
}

int main(void) {
    LNode head = {0, NULL}; // 头结点，不存放有效数据。
    int i, x;
    LNode *p;

    if (!ListInsert(&head, 1, 10) || !ListInsert(&head, 2, 20) ||
        !ListInsert(&head, 3, 30)) {
        fprintf(stderr, "Failed to build list.\n");
    } else {
        printf("Before: ");
        PrintList(&head);
        printf("Enter position i and value x: ");
        if (scanf("%d%d", &i, &x) != 2) {
            printf("Invalid input.\n");
        } else if (ListInsert(&head, i, x)) {
            printf("After:  ");
            PrintList(&head);
        } else {
            printf("Insertion failed: invalid position or insufficient memory.\n");
        }
    }

    // 释放动态申请的数据结点，头结点是局部变量，不需要 free。
    while (head.next != NULL) {
        p = head.next;
        head.next = p->next;
        free(p);
    }
    return 0;
}
