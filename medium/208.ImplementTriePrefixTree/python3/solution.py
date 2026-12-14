class Trie:
    def __init__(self):
        self.is_end = False
        self.child: dict[str, "Trie"] = {}

    def insert(self, word: str) -> None:
        node = self
        for c in word:
            if c not in node.child:
                node.child[c] = Trie()
            node = node.child[c]

        node.is_end = True
        

    def search(self, word: str) -> bool:
        node = self
        for c in word:
            if c not in node.child:
                return False
            node = node.child[c]

        return node.is_end

    def startsWith(self, prefix: str) -> bool:
        node = self
        for c in prefix:
            if c not in node.child:
                return False
            node = node.child[c]
        return True
        


# Your Trie object will be instantiated and called as such:
# obj = Trie()
# obj.insert(word)
# param_2 = obj.search(word)
# param_3 = obj.startsWith(prefix)