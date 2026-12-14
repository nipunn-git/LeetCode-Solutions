#include <stdbool.h>
#include <stddef.h>

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

bool checkBST(struct TreeNode* node, long long* must_be_gt, long long* must_be_lt) {
    if (node == NULL) {
        return true;
    }

    long long val = node->val;
    if (must_be_gt != NULL && val <= *must_be_gt) {
        return false;
    }
    if (must_be_lt != NULL && val >= *must_be_lt) {
        return false;
    }

    return checkBST(node->left, must_be_gt, &val) &&
           checkBST(node->right, &val, must_be_lt);
}

bool isValidBST(struct TreeNode* root) {
    return checkBST(root, NULL, NULL);
}