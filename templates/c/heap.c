#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    long long *data;
    size_t capacity;
    size_t size;
    bool min_heap;
} IntHeap;

static bool heap_before(const IntHeap *heap, long long a, long long b) {
    return heap->min_heap ? a < b : a > b;
}

static void heap_sift_down(IntHeap *heap, size_t index) {
    long long value = heap->data[index];

    while (index < heap->size / 2) {
        size_t child = index * 2 + 1;
        if (child + 1 < heap->size &&
            heap_before(heap, heap->data[child + 1], heap->data[child])) {
            child++;
        }
        if (!heap_before(heap, heap->data[child], value))
            break;
        heap->data[index] = heap->data[child];
        index = child;
    }
    heap->data[index] = value;
}

IntHeap *heap_init(size_t capacity, bool min_heap) {
    if (capacity > SIZE_MAX / sizeof(long long))
        return NULL;

    IntHeap *heap = malloc(sizeof(*heap));
    if (!heap)
        return NULL;

    *heap = (IntHeap){.capacity = capacity, .min_heap = min_heap};
    if (capacity > 0) {
        heap->data = malloc(capacity * sizeof(*heap->data));
        if (!heap->data) {
            free(heap);
            return NULL;
        }
    }
    return heap;
}

void heap_free(IntHeap *heap) {
    if (heap) {
        free(heap->data);
        free(heap);
    }
}

/* Build in place after filling the first count entries of heap->data. */
bool heap_build(IntHeap *heap, size_t count) {
    if (count > heap->capacity)
        return false;
    heap->size = count;

    for (size_t i = count / 2; i > 0; i--)
        heap_sift_down(heap, i - 1);
    return true;
}

bool heap_push(IntHeap *heap, long long value) {
    if (heap->size == heap->capacity)
        return false;

    size_t index = heap->size++;
    while (index > 0) {
        size_t parent = (index - 1) / 2;
        if (!heap_before(heap, value, heap->data[parent]))
            break;
        heap->data[index] = heap->data[parent];
        index = parent;
    }
    heap->data[index] = value;
    return true;
}

bool heap_top(const IntHeap *heap, long long *out) {
    if (heap->size == 0)
        return false;
    *out = heap->data[0];
    return true;
}

bool heap_pop(IntHeap *heap, long long *out) {
    if (!heap_top(heap, out))
        return false;
    if (--heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heap_sift_down(heap, 0);
    }
    return true;
}
