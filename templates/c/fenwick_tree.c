#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* Type is the value and sum type. Public indices are zero-based. */
#define FENWICK_TREE_DEFINE(Type, Name)                                         \
    struct Name {                                                               \
        Type *data;                                                             \
        size_t size;                                                            \
    };                                                                          \
                                                                                \
    struct Name *Name##_init(size_t n) {                                        \
        if (n >= SIZE_MAX / sizeof(Type))                                       \
            return NULL;                                                        \
                                                                                \
        struct Name *tree = malloc(sizeof(*tree));                              \
        if (!tree)                                                              \
            return NULL;                                                        \
                                                                                \
        tree->data = malloc((n + 1) * sizeof(*tree->data));                     \
        if (!tree->data) {                                                      \
            free(tree);                                                         \
            return NULL;                                                        \
        }                                                                       \
        tree->size = n;                                                         \
        for (size_t i = 0; i <= n; i++)                                         \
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
    static inline size_t Name##_lowbit(size_t i) {                              \
        return i & (0 - i);                                                     \
    }                                                                           \
                                                                                \
    /* Add delta at index. Requires index < tree->size. */                      \
    void Name##_add(struct Name *tree, size_t index, Type delta) {              \
        for (size_t i = index + 1; i <= tree->size;) {                          \
            tree->data[i] += delta;                                             \
            size_t step = Name##_lowbit(i);                                     \
            if (step > tree->size - i)                                          \
                break;                                                          \
            i += step;                                                          \
        }                                                                       \
    }                                                                           \
                                                                                \
    /* Sum [0, end). Requires end <= tree->size. */                             \
    Type Name##_prefix_sum(const struct Name *tree, size_t end) {               \
        Type sum = 0;                                                           \
                                                                                \
        for (size_t i = end; i > 0; i -= Name##_lowbit(i))                      \
            sum += tree->data[i];                                               \
        return sum;                                                             \
    }                                                                           \
                                                                                \
    /* Sum [left, right). Requires left <= right <= tree->size. */              \
    Type Name##_range_sum(const struct Name *tree, size_t left, size_t right) { \
        return Name##_prefix_sum(tree, right) - Name##_prefix_sum(tree, left);  \
    }

#ifndef FENWICK_TREE_NO_DEFAULT
FENWICK_TREE_DEFINE(long long, FenwickTree)
#endif
