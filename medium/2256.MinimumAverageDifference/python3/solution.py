class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        left = 0
        right = sum(nums)
        min_ = 2**31
        min_index = 0
        n = len(nums)
        for i in range(len(nums)):
            left += nums[i]
            right -= nums[i]
            # min_ = min(min_, abs((left / (i + 1) )- (right / (n - i))))
            if i == n-1:
                diff = left / n
            else:
                diff = abs((left // (i + 1) )- (right // (n - i-1)))
            if (diff < min_):
                min_ = diff
                min_index = i

        return min_index
