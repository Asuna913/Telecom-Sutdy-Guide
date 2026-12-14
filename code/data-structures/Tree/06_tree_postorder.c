#include <stdio.h>

// 二叉树结点：数据域、左孩子指针、右孩子指针。
typedef struct TreeNode {
    char data;
    struct TreeNode *left, *right;
} TreeNode;

// 后序遍历：左 -> 右 -> 根。
// 每次递归都把当前结点看作一棵子树的根，重复同样的操作。
void PostOrder(TreeNode *p) {
    if (p == NULL) return; // 递归出口：遇到空指针，返回上一层调用。
    PostOrder(p->left);     // 1. 先按后序遍历整个左子树。
    PostOrder(p->right);    // 2. 再遍历整个右子树。
    printf("%c ", p->data); // 3. 左右子树都遍历结束，最后访问当前根。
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
    // 先遍历 A 的左子树，得到 D、E、B，再访问 C，最后访问根 A。
    printf("Postorder: ");
    PostOrder(&a); // 从根结点 A 开始，预期输出：D E B C A。
    printf("\n");
    return 0;
}
