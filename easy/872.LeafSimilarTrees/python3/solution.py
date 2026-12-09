# Definition for a binary tree node.
# class TreeNode:
#     def __init__(self, val=0, left=None, right=None):
#         self.val = val
#         self.left = left
#         self.right = right

def dfs(root, q):
    if root is None:
        return
    
    dfs(root.left, q)
    if not (root.left or root.right):
        q.append(root.val)
        return
    dfs(root.right, q)
class Solution:
    def leafSimilar(self, root1: TreeNode | None, root2: TreeNode | None) -> bool:
        q1 = deque([])
        q2 = deque([])
        dfs(root1, q1)
        dfs(root2, q2)

        while q1 and q2:
            ele1 = q1.popleft()
            ele2 = q2.popleft()
            if ele1 != ele2:
                return False

        return not (q1 or q2)