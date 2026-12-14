#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Type is the integer type of node indices. Node 0 is the root, and child
 * index 0 means no child.
 */
#define TRIE_DEFINE(Type, Name)                                            \
    struct Name##_node {                                                   \
        Type child[26];                                                    \
        bool terminal;                                                     \
    };                                                                     \
                                                                           \
    struct Name {                                                          \
        struct Name##_node *nodes;                                         \
        size_t capacity;                                                   \
        size_t size;                                                       \
    };                                                                     \
                                                                           \
    struct Name *Name##_init(size_t capacity) {                            \
        if (capacity > SIZE_MAX / sizeof(struct Name##_node) ||            \
            (size_t)(Type)capacity != capacity)                            \
            return NULL;                                                   \
                                                                           \
        struct Name *trie = malloc(sizeof(*trie));                         \
        if (!trie)                                                         \
            return NULL;                                                   \
                                                                           \
        *trie = (struct Name){.capacity = capacity};                       \
        if (capacity > 0) {                                                \
            trie->nodes = malloc(capacity * sizeof(*trie->nodes));         \
            if (!trie->nodes) {                                            \
                free(trie);                                                \
                return NULL;                                               \
            }                                                              \
            trie->nodes[0] = (struct Name##_node){0};                      \
            trie->size = 1;                                                \
        }                                                                  \
        return trie;                                                       \
    }                                                                      \
                                                                           \
    void Name##_free(struct Name *trie) {                                  \
        if (trie) {                                                        \
            free(trie->nodes);                                             \
            free(trie);                                                    \
        }                                                                  \
    }                                                                      \
                                                                           \
    static inline bool Name##_letter(char ch) {                            \
        return ch >= 'a' && ch <= 'z';                                     \
    }                                                                      \
                                                                           \
    bool Name##_insert(struct Name *trie, const char *word) {              \
        if (trie->size == 0)                                               \
            return false;                                                  \
                                                                           \
        for (const char *ch = word; *ch; ch++) {                           \
            if (!Name##_letter(*ch))                                       \
                return false;                                              \
        }                                                                  \
                                                                           \
        size_t node = 0;                                                   \
        while (*word && trie->nodes[node].child[*word - 'a'] != 0) {       \
            node = (size_t)trie->nodes[node].child[*word - 'a'];           \
            word++;                                                        \
        }                                                                  \
                                                                           \
        if (strlen(word) > trie->capacity - trie->size)                    \
            return false;                                                  \
                                                                           \
        for (; *word; word++) {                                            \
            size_t next = trie->size++;                                    \
            trie->nodes[next] = (struct Name##_node){0};                   \
            trie->nodes[node].child[*word - 'a'] = (Type)next;             \
            node = next;                                                   \
        }                                                                  \
        trie->nodes[node].terminal = true;                                 \
        return true;                                                       \
    }                                                                      \
                                                                           \
    static const struct Name##_node *Name##_walk(const struct Name *trie,  \
                                                 const char *word) {       \
        if (trie->size == 0)                                               \
            return NULL;                                                   \
                                                                           \
        size_t node = 0;                                                   \
        for (; *word; word++) {                                            \
            if (!Name##_letter(*word))                                     \
                return NULL;                                               \
            node = (size_t)trie->nodes[node].child[*word - 'a'];           \
            if (node == 0)                                                 \
                return NULL;                                               \
        }                                                                  \
        return &trie->nodes[node];                                         \
    }                                                                      \
                                                                           \
    bool Name##_search(const struct Name *trie, const char *word) {        \
        const struct Name##_node *node = Name##_walk(trie, word);          \
        return node && node->terminal;                                     \
    }                                                                      \
                                                                           \
    bool Name##_starts_with(const struct Name *trie, const char *prefix) { \
        return Name##_walk(trie, prefix) != NULL;                          \
    }

#ifndef TRIE_NO_DEFAULT
TRIE_DEFINE(size_t, Trie)
#endif
