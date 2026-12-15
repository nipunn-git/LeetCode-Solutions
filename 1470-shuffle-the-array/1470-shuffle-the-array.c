void* malloc(unsigned long size);

int* shuffle(int* nums, int numsSize, int n, int* returnSize) {
    *returnSize = numsSize;
    int* result = malloc(numsSize*sizeof(int));
    
    for (int i=0; i<n; i++) {
        result[2*i] = nums[i];
        result[2*i+1] = nums[n+i];
    }
    
    return result;
}