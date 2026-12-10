class Solution:
    def longestConsecutive(self, nums: list[int]) -> int:
        dp = set(nums)
        max_seq = int(len(nums) != 0)
        for num in dp:
            seq = 0
            if num - 1 in dp:
                continue
            while num in dp:
                seq += 1
                num += 1
            max_seq = max(max_seq, seq)

        return max_seq
