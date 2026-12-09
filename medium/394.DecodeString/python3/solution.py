class Solution:
    def decodeString(self, s: str) -> str:
        stack = []
        repeats = []
        curr_str = ""
        k = 0
        for c in s:
            if c.isdigit():
                k = k * 10 + int(c)

            elif c == "[":
                stack.append(curr_str)
                repeats.append(k)
                curr_str = ""
                k = 0
            elif c == "]":
                repeat = repeats.pop()
                prev_str = stack.pop()
                curr_str = prev_str + curr_str * repeat
            else:
                curr_str += c
        return curr_str

    def decoded_length(self, s: str) -> int:
        stack = [0]
        count = 0
        k = 0

        for ch in s:
            if ch.isdigit():
                if k == -1:
                    k = 0
                k = k * 10 + int(ch)
            elif ch == "[":
                stack.append(k)
                k = 0
                stack.append(0)
            elif ch == "]":
                count = stack.pop()
                repeat = stack.pop()
                stack[-1] += repeat * count
            else:
                stack[-1] += 1

        return stack[0]
