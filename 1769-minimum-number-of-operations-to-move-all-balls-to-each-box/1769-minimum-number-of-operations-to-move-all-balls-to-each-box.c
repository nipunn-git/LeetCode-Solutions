#include <stdlib.h>
#include <string.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* minOperations(char* boxes, int* returnSize) {
    int n = (int)strlen(boxes);
    *returnSize = n;

    int* ans = (int*)calloc((size_t)n, sizeof(int));
    if (!ans) {
        return NULL;
    }

    int moves = 0;
    int balls = 0;

    // Left pass: cost contributed by balls at indices < i
    for (int i = 0; i < n; i++) {
        ans[i] += moves;
        if (boxes[i] == '1') {
            balls++;
        }
        moves += balls;
    }

    moves = 0;
    balls = 0;

    // Right pass: cost contributed by balls at indices > i
    for (int i = n - 1; i >= 0; i--) {
        ans[i] += moves;
        if (boxes[i] == '1') {
            balls++;
        }
        moves += balls;
    }

    return ans;
}