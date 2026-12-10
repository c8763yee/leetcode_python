class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        dp = {}
        max_len = 0
        start= 0
        for end, c in enumerate(s):
            if c in dp and dp[c] >= start:
                start = dp[c]+1
            dp[c] = end
            max_len = max(max_len, end - start + 1)

        return max_len