#include <stdio.h>

// 二叉树结点定义（二叉链表结构）：每个结点包含数据和左右孩子指针
typedef struct TreeNode {
    char data;                      // 数据域：存放当前结点的字符数据
    struct TreeNode *left, *right;  // 指针域：分别指向左孩子和右孩子，没有孩子时为 NULL
} TreeNode;

/*
 * 三种遍历的核心口诀（看“根结点”在什么时候被访问）：
 * - 先序遍历：根 -> 左 -> 右（一上来就访问根）
 * - 中序遍历：左 -> 根 -> 右（走完左边再访问根）
 * - 后序遍历：左 -> 右 -> 根（左右都走完最后访问根）
 * 注：这里直接用 printf 打印结点，等价于教材伪代码里的 visit(p)
 */

// 1. 先序遍历：根 -> 左 -> 右
// 以 main 中的树为例，输出顺序为：A B D E C
void PreOrder(TreeNode *p) {
    if (p == NULL) return;          // 递归出口：遇到空结点（NULL）说明到底了，退回上一层
    printf("%c ", p->data);         // 第一步（根）：访问并打印当前结点（相当于 visit(p)）
    PreOrder(p->left);              // 第二步（左）：递归先序遍历整个左子树
    PreOrder(p->right);             // 第三步（右）：递归先序遍历整个右子树
}

// 2. 中序遍历：左 -> 根 -> 右
// 以 main 中的树为例，输出顺序为：D B E A C
void InOrder(TreeNode *p) {
    if (p == NULL) return;          // 递归出口：当前分支为空，直接返回上一层
    InOrder(p->left);               // 第一步（左）：先把当前结点的左子树全部走完
    printf("%c ", p->data);         // 第二步（根）：左边走完后，再回来访问当前结点
    InOrder(p->right);              // 第三步（右）：最后递归遍历右子树
}

// 3. 后序遍历：左 -> 右 -> 根
// 以 main 中的树为例，输出顺序为：D E B C A
void PostOrder(TreeNode *p) {
    if (p == NULL) return;          // 递归出口：当前分支为空，直接返回上一层
    PostOrder(p->left);             // 第一步（左）：先递归遍历完整个左子树
    PostOrder(p->right);            // 第二步（右）：再递归遍历完整个右子树
    printf("%c ", p->data);         // 第三步（根）：左右孩子都处理完了，最后才访问当前结点
}

int main(void) {
    /*
     * 自底向上构建二叉树（先建叶子，再挂到父结点上，这样才能用 & 取到孩子地址）：
     *        A
     *       / \
     *      B   C
     *     / \
     *    D   E
     */
    TreeNode d = {'D', NULL, NULL}, e = {'E', NULL, NULL}; // D、E 是叶子结点，左右指针都为 NULL
    TreeNode b = {'B', &d, &e}, c = {'C', NULL, NULL};     // B 的左右孩子分别是 D 和 E；C 是叶子结点
    TreeNode a = {'A', &b, &c};                            // 根结点 A 的左右孩子分别是 B 和 C

    // 在控制台先画出这棵树的形状，方便对照下面的遍历结果
    printf("    A\n   / \\\n  B   C\n / \\\nD   E\n\n");

    // 传入根结点地址 &a，分别演示先序、中序、后序三种遍历结果
    printf("Preorder:  "); PreOrder(&a);
    printf("\nInorder:   "); InOrder(&a);
    printf("\nPostorder: "); PostOrder(&a);
    printf("\n");

    return 0;
}
