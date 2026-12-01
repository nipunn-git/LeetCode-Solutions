/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

static int checkHeight(struct TreeNode* node) {
    if (!node) {
        return 0;
    }

    int left = checkHeight(node->left);
    if (left == -1) {
        return -1;
    }

    int right = checkHeight(node->right);
    if (right == -1) {
        return -1;
    }

    int diff = left - right;
    if (diff < 0) {
        diff = -diff;
    }
    if (diff > 1) {
        return -1;
    }

    return 1 + (left > right ? left : right);
}

bool isBalanced(struct TreeNode* root) {
    return checkHeight(root) != -1;
}