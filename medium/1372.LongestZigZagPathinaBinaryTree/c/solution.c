/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

#define max(a, b)                                                              \
    __extension__({                                                            \
        __auto_type lc_left = (a);                                             \
        __auto_type lc_right = (b);                                            \
        __typeof__(lc_left + lc_right) lc_x = lc_left, lc_y = lc_right;        \
        lc_y ^ ((lc_x ^ lc_y) & -(lc_x > lc_y));                               \
    })

#define max3(a, b, c)                                                          \
    __extension__({                                                            \
        __auto_type a_ = (a);                                                  \
        __auto_type b_ = (b);                                                  \
        __auto_type c_ = (c);                                                  \
        max(a_, max(b_, c_));                                                  \
    })

void dfs(struct TreeNode* root, int left_len, int right_len, int* max_len) {
    if (root == NULL)
        return;
    *max_len = max3(*max_len, left_len, right_len);
    dfs(root->left, right_len + 1, 0, max_len);
    dfs(root->right, 0, left_len + 1, max_len);
}

int longestZigZag(struct TreeNode* root) {
    if (root == NULL)
        return 0;
    int ans = 0;
    dfs(root, 0, 0, &ans);
    return ans;
}