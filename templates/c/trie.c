#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t child[26];
    bool terminal;
} TrieNode;

typedef struct {
    TrieNode *nodes;
    size_t capacity;
    size_t size;
} Trie;

/* Node 0 is the root. Child index 0 means no child. */
Trie *trie_init(size_t capacity) {
    if (capacity > SIZE_MAX / sizeof(TrieNode))
        return NULL;

    Trie *trie = malloc(sizeof(*trie));
    if (!trie)
        return NULL;

    *trie = (Trie){.capacity = capacity};
    if (capacity > 0) {
        trie->nodes = malloc(capacity * sizeof(*trie->nodes));
        if (!trie->nodes) {
            free(trie);
            return NULL;
        }
        trie->nodes[0] = (TrieNode){0};
        trie->size = 1;
    }
    return trie;
}

void trie_free(Trie *trie) {
    if (trie) {
        free(trie->nodes);
        free(trie);
    }
}

static bool trie_letter(char ch) {
    return ch >= 'a' && ch <= 'z';
}

bool trie_insert(Trie *trie, const char *word) {
    if (trie->size == 0)
        return false;

    for (const char *ch = word; *ch; ch++) {
        if (!trie_letter(*ch))
            return false;
    }

    size_t node = 0;
    while (*word && trie->nodes[node].child[*word - 'a'] != 0) {
        node = trie->nodes[node].child[*word - 'a'];
        word++;
    }

    if (strlen(word) > trie->capacity - trie->size)
        return false;

    for (; *word; word++) {
        size_t next = trie->size++;
        trie->nodes[next] = (TrieNode){0};
        trie->nodes[node].child[*word - 'a'] = next;
        node = next;
    }
    trie->nodes[node].terminal = true;
    return true;
}

static const TrieNode *trie_walk(const Trie *trie, const char *word) {
    if (trie->size == 0)
        return NULL;

    size_t node = 0;
    for (; *word; word++) {
        if (!trie_letter(*word))
            return NULL;
        node = trie->nodes[node].child[*word - 'a'];
        if (node == 0)
            return NULL;
    }
    return &trie->nodes[node];
}

bool trie_search(const Trie *trie, const char *word) {
    const TrieNode *node = trie_walk(trie, word);
    return node && node->terminal;
}

bool trie_starts_with(const Trie *trie, const char *prefix) {
    return trie_walk(trie, prefix) != NULL;
}
