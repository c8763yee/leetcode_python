/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

int dfs2(struct TreeNode *root, long long sum, int target)
{
    if (!root)
        return 0;

    sum += root->val;

    return (sum == target)
         + dfs2(root->left, sum, target)
         + dfs2(root->right, sum, target);
}

int dfs1(struct TreeNode* root, int targetSum){
    if (root == NULL) return 0;
    return dfs2(root, 0UL, targetSum) + dfs1(root->left, targetSum) + dfs1(root->right, targetSum);
}
int pathSum(struct TreeNode* root, int targetSum) {
    return dfs1(root, targetSum);
}