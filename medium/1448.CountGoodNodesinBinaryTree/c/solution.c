/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */



int find_good(struct TreeNode*node, int max){
    if (node == NULL) return 0;

    int is_good = node->val >= max;
    if (is_good){
        max = node->val;
    }
    return is_good+find_good(node->left, max)+find_good(node->right, max);
}

int goodNodes(struct TreeNode* root){
    return find_good(root, root->val);
}