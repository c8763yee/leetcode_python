#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* Type is the integer type of node indices and set sizes. */
#define DSU_DEFINE(Type, Name)                                   \
    struct Name {                                                \
        Type *parent;                                            \
        Type *size;                                              \
        size_t components;                                       \
    };                                                           \
                                                                 \
    void Name##_free(struct Name *dsu) {                         \
        if (dsu) {                                               \
            free(dsu->parent);                                   \
            free(dsu->size);                                     \
            free(dsu);                                           \
        }                                                        \
    }                                                            \
                                                                 \
    struct Name *Name##_init(size_t n) {                         \
        if (n > SIZE_MAX / sizeof(Type) || (size_t)(Type)n != n) \
            return NULL;                                         \
                                                                 \
        struct Name *dsu = malloc(sizeof(*dsu));                 \
        if (!dsu)                                                \
            return NULL;                                         \
                                                                 \
        *dsu = (struct Name){.components = n};                   \
        if (n == 0)                                              \
            return dsu;                                          \
                                                                 \
        dsu->parent = malloc(n * sizeof(*dsu->parent));          \
        if (!dsu->parent) {                                      \
            Name##_free(dsu);                                    \
            return NULL;                                         \
        }                                                        \
        dsu->size = malloc(n * sizeof(*dsu->size));              \
        if (!dsu->size) {                                        \
            Name##_free(dsu);                                    \
            return NULL;                                         \
        }                                                        \
        for (size_t i = 0; i < n; i++) {                         \
            dsu->parent[i] = (Type)i;                            \
            dsu->size[i] = 1;                                    \
        }                                                        \
        return dsu;                                              \
    }                                                            \
                                                                 \
    Type Name##_find(struct Name *dsu, Type node) {              \
        while (dsu->parent[node] != node) {                      \
            dsu->parent[node] = dsu->parent[dsu->parent[node]];  \
            node = dsu->parent[node];                            \
        }                                                        \
        return node;                                             \
    }                                                            \
                                                                 \
    bool Name##_union(struct Name *dsu, Type a, Type b) {        \
        Type root_a = Name##_find(dsu, a);                       \
        Type root_b = Name##_find(dsu, b);                       \
        if (root_a == root_b)                                    \
            return false;                                        \
                                                                 \
        if (dsu->size[root_a] < dsu->size[root_b]) {             \
            Type swap = root_a;                                  \
            root_a = root_b;                                     \
            root_b = swap;                                       \
        }                                                        \
                                                                 \
        dsu->parent[root_b] = root_a;                            \
        dsu->size[root_a] += dsu->size[root_b];                  \
        dsu->components--;                                       \
        return true;                                             \
    }                                                            \
                                                                 \
    Type Name##_component_size(struct Name *dsu, Type node) {    \
        return dsu->size[Name##_find(dsu, node)];                \
    }

#ifndef DSU_NO_DEFAULT
DSU_DEFINE(size_t, Dsu)
#endif
