/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* transformArray(int* nums, int numsSize, int* returnSize) {

    int* result=malloc(sizeof(int)*101);
    int count=0;

    for(int i=0; i<numsSize; i++)
    {
        if(nums[i]%2==0)
        {
            nums[i]=0;
            result[count]=nums[i];
            count++;
        }

        else{
            nums[i]=1;
            result[count]=nums[i];
            count++;
        }
    }

    int zeros = 0;
    for (int i = 0; i < numsSize; i++) {
        if (result[i] == 0) {
            zeros++;
        }
    }
    for (int i = 0; i < zeros; i++) {
        result[i] = 0;
    }
    for (int i = zeros; i < numsSize; i++) {
        result[i] = 1;
    }

    *returnSize=numsSize;
    return result;    
}