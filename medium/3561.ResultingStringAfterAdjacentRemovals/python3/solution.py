class Solution:
    def resultingString(self, s: str) -> str:
        stack = []
        for c in s:
            i = ord(c) - 97  # 25
            if stack == []:
                stack.append(i)
                continue

            top = stack[-1]
            if abs(top - i) == 25 or abs(top - i) == 1:
                stack.pop()
            else:
                stack.append(i)
        return "".join(map(lambda x: chr(x + 97), stack))
