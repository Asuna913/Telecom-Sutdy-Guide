#include <stdio.h>

// 二叉树结点：数据域、左孩子指针、右孩子指针。
typedef struct TreeNode {
    char data;
    struct TreeNode *left, *right;
} TreeNode;

// 先序遍历：根 -> 左 -> 右。
// 每次递归都把当前结点看作一棵子树的根，重复同样的操作。
void PreOrder(TreeNode *p) {
    if (p == NULL) return; // 递归出口：遇到空指针，返回上一层调用。
    printf("%c ", p->data); // 1. 先访问当前根结点。
    PreOrder(p->left);      // 2. 按先序遍历整个左子树。
    PreOrder(p->right);     // 3. 左子树遍历结束，再遍历整个右子树。
}

int main(void) {
    /*
     *        A
     *       / \
     *      B   C
     *     / \
     *    D   E
     */
    // 先创建孩子，再用孩子的地址连接父结点；NULL 表示没有孩子。
    TreeNode d = {'D', NULL, NULL}, e = {'E', NULL, NULL};
    TreeNode b = {'B', &d, &e}, c = {'C', NULL, NULL};
    TreeNode a = {'A', &b, &c};

    printf("    A\n   / \\\n  B   C\n / \\\nD   E\n\n");
    // 先访问 A，再遍历左子树 B、D、E，最后遍历右子树 C。
    printf("Preorder: ");
    PreOrder(&a); // 从根结点 A 开始，预期输出：A B D E C。
    printf("\n");
    return 0;
}
