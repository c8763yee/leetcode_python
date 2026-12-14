class Solution:
    def successfulPairs(
        self, spells: list[int], potions: list[int], success: int
    ) -> list[int]:
        potions.sort()
        n = len(potions)
        ret = [0 for _ in spells]

        for i, spell in enumerate(spells):
            left = 0
            right = n
            while left < right:
                mid = (left + right) // 2
                if potions[mid] * spell >= success:
                    right = mid
                else:
                    left = mid + 1
            ret[i] = n-left

        return ret
