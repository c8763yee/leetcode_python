/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* simulateArray(int* nums, int numsSize, int k, int* returnSize) {
    int* updated = calloc(numsSize, sizeof(int));
    memcpy(updated, nums, numsSize*sizeof(int));
    for (int tmp = 0; tmp < k; tmp++) {
        for (int i = 0; i < numsSize; i++) {
            updated[i] = (i > 0 && nums[i] > nums[i - 1]) - (i < numsSize - 1 && nums[i] <= nums[i + 1]) + updated[i];
        }
        // nums = updated;
        memcpy(nums, updated, numsSize*sizeof(int));
    }
    *returnSize = numsSize;
    return updated;
}