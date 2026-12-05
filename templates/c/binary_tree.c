#include <stddef.h>

/* LeetCode 提供 struct TreeNode。-DLC_LOCAL_NODES 可用於本機測試。 */
#ifdef LC_LOCAL_NODES
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
#endif

typedef void (*TreeVisit)(int value, void *context);

void tree_preorder(const struct TreeNode *root, TreeVisit visit, void *context) {
    if (!root)
        return;
    visit(root->val, context);
    tree_preorder(root->left, visit, context);
    tree_preorder(root->right, visit, context);
}

void tree_inorder(const struct TreeNode *root, TreeVisit visit, void *context) {
    if (!root)
        return;
    tree_inorder(root->left, visit, context);
    visit(root->val, context);
    tree_inorder(root->right, visit, context);
}

void tree_postorder(const struct TreeNode *root, TreeVisit visit, void *context) {
    if (!root)
        return;
    tree_postorder(root->left, visit, context);
    tree_postorder(root->right, visit, context);
    visit(root->val, context);
}

struct TreeNode *bst_find(struct TreeNode *root, int value) {
    while (root && root->val != value) {
        root = value < root->val ? root->left : root->right;
    }
    return root;
}
