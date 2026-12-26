int minMoves(int* nums, int numsSize) {
    int maxVal = nums[0];
    long long sum = nums[0];

    for (int i = 1; i < numsSize; i++) {
        if (nums[i] > maxVal) {
            maxVal = nums[i];
        }
        sum += nums[i];
    }

    return (int)((long long)maxVal * numsSize - sum);
}