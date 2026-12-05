#include <stddef.h>

typedef struct {
    long long *data;
    size_t size;
} FenwickTree;

/* buffer has n + 1 elements. Public indices are zero-based. */
FenwickTree fenwick_init(long long *buffer, size_t n) {
    for (size_t i = 0; i <= n; i++)
        buffer[i] = 0;
    return (FenwickTree){.data = buffer, .size = n};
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
