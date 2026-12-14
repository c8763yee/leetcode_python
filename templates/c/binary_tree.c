#include <stddef.h>

/* LeetCode 提供 struct TreeNode。-DLC_LOCAL_NODES 可用於本機測試。 */
#ifdef LC_LOCAL_NODES
struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};
#endif

/* Node must have val, left and right members. */
#define BINARY_TREE_DEFINE(Node, Name)                                          \
    typedef void (*Name##_visit)(__typeof__(((Node *)NULL)->val) value,         \
                                 void *context);                                \
                                                                                \
    void Name##_preorder(const Node *root, Name##_visit visit, void *context) { \
        if (!root)                                                              \
            return;                                                             \
        visit(root->val, context);                                              \
        Name##_preorder(root->left, visit, context);                            \
        Name##_preorder(root->right, visit, context);                           \
    }                                                                           \
                                                                                \
    void Name##_inorder(const Node *root, Name##_visit visit, void *context) {  \
        if (!root)                                                              \
            return;                                                             \
        Name##_inorder(root->left, visit, context);                             \
        visit(root->val, context);                                              \
        Name##_inorder(root->right, visit, context);                            \
    }                                                                           \
                                                                                \
    void Name##_postorder(const Node *root, Name##_visit visit,                 \
                          void *context) {                                      \
        if (!root)                                                              \
            return;                                                             \
        Name##_postorder(root->left, visit, context);                           \
        Name##_postorder(root->right, visit, context);                          \
        visit(root->val, context);                                              \
    }                                                                           \
                                                                                \
    Node *Name##_bst_find(Node *root, __typeof__(((Node *)NULL)->val) value) {  \
        while (root && root->val != value) {                                    \
            root = value < root->val ? root->left : root->right;                \
        }                                                                       \
        return root;                                                            \
    }

#ifndef BINARY_TREE_NO_DEFAULT
BINARY_TREE_DEFINE(struct TreeNode, Tree)
#endif
