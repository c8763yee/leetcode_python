#include <stddef.h>

typedef struct {
    long long *data;
    size_t size;
} SegmentTree;

/* buffer has 2 * n elements. values has n elements. */
SegmentTree segment_tree_build(long long *buffer, const int *values, size_t n) {
    for (size_t i = 0; i < n; i++)
        buffer[n + i] = values[i];

    for (size_t i = n; i > 1;) {
        i--;
        buffer[i] = buffer[i * 2] + buffer[i * 2 + 1];
    }
    return (SegmentTree){.data = buffer, .size = n};
}

/* Set one element. Requires index < tree->size. */
void segment_tree_set(SegmentTree *tree, size_t index, long long value) {
    size_t node = index + tree->size;
    tree->data[node] = value;

    while (node > 1) {
        node /= 2;
        tree->data[node] = tree->data[node * 2] + tree->data[node * 2 + 1];
    }
}

/* Sum [left, right). Requires left <= right <= tree->size. */
long long segment_tree_sum(const SegmentTree *tree, size_t left, size_t right) {
    long long sum = 0;
    left += tree->size;
    right += tree->size;

    while (left < right) {
        if (left % 2 != 0)
            sum += tree->data[left++];
        if (right % 2 != 0)
            sum += tree->data[--right];
        left /= 2;
        right /= 2;
    }
    return sum;
}
