class Solution:
    def twoSum(self, nums: list[int], target: int) -> list[int]:
        dp = {}
        for i, e in enumerate(nums):
            if e in dp:
                return [dp[e], i]

            dp[target-e] = i


        return [-1,-1]