#include <stdio.h>

#define MAX_SIZE 100 // 本例队列最多保存 100 次入队的结点。

// 二叉链表：每个结点包含数据、左孩子指针和右孩子指针。
typedef struct TreeNode {
    char data;
    struct TreeNode *left, *right;
} TreeNode;

// 层次遍历：从上到下，每一层从左到右访问。
// 成功返回 1；结点总数超过队列容量时返回 0。
int LevelOrder(TreeNode *root) {
    TreeNode *queue[MAX_SIZE]; // 队列保存结点地址，而不是结点本身。
    int front = 0, rear = 0;   // front 指向队头，rear 指向下一入队位置。

    if (root == NULL) return 1; // 空树没有结点需要访问。
    queue[rear++] = root;       // 第一步：根结点入队。

    while (front < rear) {      // 队列非空时，继续处理。
        TreeNode *p = queue[front++]; // 第二步：取出队头，队头后移。
        printf("%c ", p->data);       // 第三步：访问刚出队的结点。

        // 第四步：左孩子先入队，右孩子后入队，保证同层从左到右。
        // NULL 表示没有这个孩子，不需要入队。
        if (p->left != NULL) {
            if (rear >= MAX_SIZE) return 0; // 防止数组越界。
            queue[rear++] = p->left;
        }
        if (p->right != NULL) {
            if (rear >= MAX_SIZE) return 0;
            queue[rear++] = p->right;
        }
    }
    // 队列先进先出，所以本层的结点会先于下一层被访问。
    return 1;
}

int main(void) {
    /*
     *        A        第 1 层：A
     *       / \
     *      B   C      第 2 层：B C
     *     / \
     *    D   E        第 3 层：D E
     */
    TreeNode d = {'D', NULL, NULL}, e = {'E', NULL, NULL};
    TreeNode b = {'B', &d, &e}, c = {'C', NULL, NULL};
    TreeNode a = {'A', &b, &c};

    printf("    A\n   / \\\n  B   C\n / \\\nD   E\n\n");
    // 等待处理的队列依次为：[A] -> [B,C] -> [C,D,E]
    // -> [D,E] -> [E] -> []，每次访问队头。
    printf("Level order: ");
    if (!LevelOrder(&a)) {
        fprintf(stderr, "\nQueue capacity exceeded.\n");
        return 1;
    }
    printf("\n"); // 预期输出：A B C D E。
    return 0;
}

