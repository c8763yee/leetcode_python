#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* Type is the value and sum type. Leaf i is tree->data[tree->size + i]. */
#define SEGMENT_TREE_DEFINE(Type, Name)                                         \
    struct Name {                                                               \
        Type *data;                                                             \
        size_t size;                                                            \
    };                                                                          \
                                                                                \
    /* All n values start at zero. */                                           \
    struct Name *Name##_init(size_t n) {                                        \
        if (n > SIZE_MAX / sizeof(Type) / 2)                                    \
            return NULL;                                                        \
                                                                                \
        struct Name *tree = malloc(sizeof(*tree));                              \
        if (!tree)                                                              \
            return NULL;                                                        \
                                                                                \
        *tree = (struct Name){.size = n};                                       \
        if (n == 0)                                                             \
            return tree;                                                        \
                                                                                \
        tree->data = malloc(2 * n * sizeof(*tree->data));                       \
        if (!tree->data) {                                                      \
            free(tree);                                                         \
            return NULL;                                                        \
        }                                                                       \
        for (size_t i = 0; i < 2 * n; i++)                                      \
            tree->data[i] = 0;                                                  \
        return tree;                                                            \
    }                                                                           \
                                                                                \
    void Name##_free(struct Name *tree) {                                       \
        if (tree) {                                                             \
            free(tree->data);                                                   \
            free(tree);                                                         \
        }                                                                       \
    }                                                                           \
                                                                                \
    /* Recompute internal nodes after writing leaves directly. */               \
    void Name##_build(struct Name *tree) {                                      \
        for (size_t i = tree->size; i > 1;) {                                   \
            i--;                                                                \
            tree->data[i] = tree->data[i * 2] + tree->data[i * 2 + 1];          \
        }                                                                       \
    }                                                                           \
                                                                                \
    /* Set one element. Requires index < tree->size. */                         \
    void Name##_set(struct Name *tree, size_t index, Type value) {              \
        size_t node = index + tree->size;                                       \
        tree->data[node] = value;                                               \
                                                                                \
        while (node > 1) {                                                      \
            node /= 2;                                                          \
            tree->data[node] = tree->data[node * 2] + tree->data[node * 2 + 1]; \
        }                                                                       \
    }                                                                           \
                                                                                \
    /* Sum [left, right). Requires left <= right <= tree->size. */              \
    Type Name##_sum(const struct Name *tree, size_t left, size_t right) {       \
        Type sum = 0;                                                           \
        left += tree->size;                                                     \
        right += tree->size;                                                    \
                                                                                \
        while (left < right) {                                                  \
            if (left % 2 != 0)                                                  \
                sum += tree->data[left++];                                      \
            if (right % 2 != 0)                                                 \
                sum += tree->data[--right];                                     \
            left /= 2;                                                          \
            right /= 2;                                                         \
        }                                                                       \
        return sum;                                                             \
    }

#ifndef SEGMENT_TREE_NO_DEFAULT
SEGMENT_TREE_DEFINE(long long, SegmentTree)
#endif
