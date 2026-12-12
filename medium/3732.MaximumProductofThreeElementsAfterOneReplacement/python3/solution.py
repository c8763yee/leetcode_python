class Solution:
    def maxProduct(self, nums: list[int]) -> int:
        x = y = 0

        for num in nums:
            v = abs(num)
            x, y = max(x, v), max(y, min(x, v))

        return x*y * 100000