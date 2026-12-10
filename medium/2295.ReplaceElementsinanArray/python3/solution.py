class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        edge = {e:i for i, e in enumerate(nums)}
        for b, a in operations:
            index = edge[b]
            nums[index] = a
            edge[a] = index

        return nums
        