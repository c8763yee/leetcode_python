#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    long long *data;
    size_t size;
} FenwickTree;

/* Public indices are zero-based. */
FenwickTree *fenwick_init(size_t n) {
    if (n >= SIZE_MAX / sizeof(long long))
        return NULL;

    FenwickTree *tree = malloc(sizeof(*tree));
    if (!tree)
        return NULL;

    tree->data = malloc((n + 1) * sizeof(*tree->data));
    if (!tree->data) {
        free(tree);
        return NULL;
    }
    tree->size = n;
    for (size_t i = 0; i <= n; i++)
        tree->data[i] = 0;
    return tree;
}

void fenwick_free(FenwickTree *tree) {
    if (tree) {
        free(tree->data);
        free(tree);
    }
}

static size_t fenwick_lowbit(size_t i) {
    return i & (0 - i);
}

/* Add delta at index. Requires index < tree->size. */
void fenwick_add(FenwickTree *tree, size_t index, long long delta) {
    for (size_t i = index + 1; i <= tree->size;) {
        tree->data[i] += delta;
        size_t step = fenwick_lowbit(i);
        if (step > tree->size - i)
            break;
        i += step;
    }
}

/* Sum [0, end). Requires end <= tree->size. */
long long fenwick_prefix_sum(const FenwickTree *tree, size_t end) {
    long long sum = 0;

    for (size_t i = end; i > 0; i -= fenwick_lowbit(i))
        sum += tree->data[i];
    return sum;
}

/* Sum [left, right). Requires left <= right <= tree->size. */
long long fenwick_range_sum(const FenwickTree *tree, size_t left, size_t right) {
    return fenwick_prefix_sum(tree, right) - fenwick_prefix_sum(tree, left);
}
