#include <stdbool.h>
#include <stddef.h>

typedef struct {
    size_t *parent;
    size_t *size;
    size_t components;
} Dsu;

Dsu dsu_init(size_t *parent, size_t *size, size_t n) {
    for (size_t i = 0; i < n; i++) {
        parent[i] = i;
        size[i] = 1;
    }
    return (Dsu){.parent = parent, .size = size, .components = n};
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
