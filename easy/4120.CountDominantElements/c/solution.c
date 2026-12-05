int countDominantElements(int* nums, int numsSize) {
    if (numsSize == 1)
        return 1;
    int cnt = (nums[0] >= nums[1]) + (nums[numsSize - 1] >= nums[numsSize - 2]);
    if (numsSize == 2)
        return cnt;
    for (int i = 1; i < numsSize - 1; i++) {
        // printf("%d vs %d\n", nums[i] * 2, (nums[i - 1] + nums[i + 1]));
        if (nums[i] * 2 >= (nums[i - 1] + nums[i + 1]))
            cnt++;
    }
    return cnt;
}