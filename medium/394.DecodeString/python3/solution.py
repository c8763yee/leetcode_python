class Solution:
    def decodeString(self,s: str) -> str:
        stack = []
        repeats = []
        curr_str = ""
        k = 0

        for ch in s:
            if ch.isdigit():
                k = k * 10 + int(ch)
            elif ch == "[":
                stack.append(curr_str)
                repeats.append(k)
                curr_str = ""
                k = 0
            elif ch == "]":
                prev_str = stack.pop()
                repeat_k = repeats.pop()
                curr_str = prev_str + curr_str * repeat_k
            else:
                curr_str += ch

        return curr_str