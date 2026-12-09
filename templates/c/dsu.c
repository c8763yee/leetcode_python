#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    size_t *parent;
    size_t *size;
    size_t components;
} Dsu;

void dsu_free(Dsu *dsu) {
    if (dsu) {
        free(dsu->parent);
        free(dsu->size);
        free(dsu);
    }
}

Dsu *dsu_init(size_t n) {
    if (n > SIZE_MAX / sizeof(size_t))
        return NULL;

    Dsu *dsu = malloc(sizeof(*dsu));
    if (!dsu)
        return NULL;

    *dsu = (Dsu){.components = n};
    if (n == 0)
        return dsu;

    dsu->parent = malloc(n * sizeof(*dsu->parent));
    if (!dsu->parent) {
        dsu_free(dsu);
        return NULL;
    }
    dsu->size = malloc(n * sizeof(*dsu->size));
    if (!dsu->size) {
        dsu_free(dsu);
        return NULL;
    }
    for (size_t i = 0; i < n; i++) {
        dsu->parent[i] = i;
        dsu->size[i] = 1;
    }
    return dsu;
}

size_t dsu_find(Dsu *dsu, size_t node) {
    while (dsu->parent[node] != node) {
        dsu->parent[node] = dsu->parent[dsu->parent[node]];
        node = dsu->parent[node];
    }
    return node;
}

bool dsu_union(Dsu *dsu, size_t a, size_t b) {
    size_t root_a = dsu_find(dsu, a);
    size_t root_b = dsu_find(dsu, b);
    if (root_a == root_b)
        return false;

    if (dsu->size[root_a] < dsu->size[root_b]) {
        size_t swap = root_a;
        root_a = root_b;
        root_b = swap;
    }

    dsu->parent[root_b] = root_a;
    dsu->size[root_a] += dsu->size[root_b];
    dsu->components--;
    return true;
}

size_t dsu_component_size(Dsu *dsu, size_t node) {
    return dsu->size[dsu_find(dsu, node)];
}
