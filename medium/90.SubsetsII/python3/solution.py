class Solution:
    def subsetsWithDup(self, nums: list[int]) -> list[list[int]]:
        nums.sort()
        n = len(nums)
        result = []

        for mask in range(1 << n):
            subset = []
            valid = True

            for i in range(n):
                selected = (mask >> i) & 1

                if (
                    i > 0
                    and nums[i] == nums[i - 1]
                    and selected
                    and not ((mask >> (i - 1)) & 1)
                ):
                    valid = False
                    break

                if selected:
                    subset.append(nums[i])

            if valid:
                result.append(subset)

        return result