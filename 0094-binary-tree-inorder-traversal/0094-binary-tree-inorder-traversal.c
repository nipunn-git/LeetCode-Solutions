int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    if (!root) {
        return NULL;
    }

    int capacity = 16;
    int* result = (int*)malloc(sizeof(int) * capacity);
    struct TreeNode** stack = (struct TreeNode**)malloc(sizeof(struct TreeNode*) * capacity);
    int stackCapacity = capacity;
    int top = 0;

    struct TreeNode* curr = root;

    while (curr != NULL || top > 0) {
        while (curr != NULL) {
            if (top == stackCapacity) {
                stackCapacity *= 2;
                stack = (struct TreeNode**)realloc(stack, sizeof(struct TreeNode*) * stackCapacity);
            }
            stack[top++] = curr;
            curr = curr->left;
        }

        curr = stack[--top];

        if (*returnSize == capacity) {
            capacity *= 2;
            result = (int*)realloc(result, sizeof(int) * capacity);
        }
        result[(*returnSize)++] = curr->val;

        curr = curr->right;
    }

    free(stack);
    return result;
}