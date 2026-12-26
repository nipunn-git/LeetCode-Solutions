/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* toggleLightBulbs(int* bulbs, int bulbsSize, int* returnSize) {
    int state[101] = {0};

    for (int i = 0; i < bulbsSize; i++) {
        state[bulbs[i]] ^= 1;
    }

    int* result = (int*)malloc(sizeof(int) * 101);
    int count = 0;

    for (int b = 1; b <= 100; b++) {
        if (state[b]) {
            result[count] = b;
            count++;
        }
    }

    *returnSize = count;
    return result;
}