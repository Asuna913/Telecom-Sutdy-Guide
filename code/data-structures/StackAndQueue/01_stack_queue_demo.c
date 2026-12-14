#include <stdio.h>

int main(void) {
    int stack[3], top = -1;         // top 是栈顶下标，-1 表示空栈。
    int queue[3], front = 0, rear = 0; // front 指向队头，rear 指向队尾的下一位置。
    int i;

    // 一、栈：像叠盘子，最后放上的最先取出（后进先出）。
    // 本例数组容量是 3，恰好存入 3 个元素。
    printf("Stack: push 10, 20, 30\n");
    for (i = 1; i <= 3; i++) {
        stack[++top] = i * 10; // 入栈：栈顶上移，再存入数据。
    }

    printf("Pop order: ");
    while (top >= 0) {
        printf("%d ", stack[top--]); // 出栈：取出栈顶，再让栈顶下移。
    }
    printf("\nStack is empty.\n\n");

    // 二、队列：像排队买票，先排队的先离开（先进先出）。
    printf("Queue: enqueue 10, 20, 30\n");
    for (i = 1; i <= 3; i++) {
        queue[rear++] = i * 10; // 入队：在队尾存入数据，队尾后移。
    }

    printf("Dequeue order: ");
    while (front < rear) {
        printf("%d ", queue[front++]); // 出队：取出队头，队头后移。
    }
    printf("\nQueue is empty.\n");

    return 0;
}
