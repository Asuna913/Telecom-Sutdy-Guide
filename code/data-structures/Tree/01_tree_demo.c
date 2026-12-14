#include <stdio.h>

// 用二叉树举例：每个结点最多有两个孩子。
// 树还可以有其他形式，并不是所有树都只有两个孩子。
typedef struct TreeNode {
    char data;              // 结点存放的数据。
    struct TreeNode *left;  // 指向左孩子，没有则为 NULL。
    struct TreeNode *right; // 指向右孩子，没有则为 NULL。
} TreeNode;

// 先序遍历：先访问自己，再访问左子树，最后访问右子树。
void PreOrder(TreeNode *root) {
    if (root == NULL) return;
    printf("%c ", root->data);
    PreOrder(root->left);
    PreOrder(root->right);
}

int main(void) {
    // 先创建孩子，再通过指针将它们连接到父结点。
    TreeNode d = {'D', NULL, NULL};
    TreeNode e = {'E', NULL, NULL};
    TreeNode b = {'B', &d, &e};
    TreeNode c = {'C', NULL, NULL};
    TreeNode a = {'A', &b, &c};
    TreeNode *root = &a; // 根指针指向整棵树的起点 A。

    // 树表示层级关系：一个父结点可以连接多个孩子。
    // A 是根结点，没有父结点。
    // A 的孩子是 B、C；B 的孩子是 D、E。
    // B、C 是兄弟结点；D、E 也是兄弟结点。
    // C、D、E 没有孩子，称为叶子结点。
    printf("    A\n");
    printf("   / \\\n");
    printf("  B   C\n");
    printf(" / \\\n");
    printf("D   E\n\n");

    printf("Root: %c\n", root->data);
    printf("Children of A: %c, %c\n", root->left->data, root->right->data);
    printf("Children of B: %c, %c\n", b.left->data, b.right->data);
    printf("Leaves: %c, %c, %c\n", c.data, d.data, e.data);
    printf("Preorder: ");
    PreOrder(root);
    printf("\n");

    return 0;
}
