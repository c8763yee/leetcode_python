#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* Cmp follows qsort: int Cmp(const void *a, const void *b) returns a negative
 * value, zero or a positive value when *a is less than, equal to or greater
 * than *b. A min heap pops the smallest element first.
 */
#define HEAP_DEFINE(Type, Name, Cmp)                                             \
    struct Name {                                                                \
        Type *data;                                                              \
        size_t capacity;                                                         \
        size_t size;                                                             \
        bool min_heap;                                                           \
    };                                                                           \
                                                                                 \
    static bool Name##_before(const struct Name *heap, Type x, Type y) {         \
        int order = Cmp(&x, &y);                                                 \
        return heap->min_heap ? order < 0 : order > 0;                           \
    }                                                                            \
                                                                                 \
    static void Name##_sift_down(struct Name *heap, size_t index) {              \
        Type value = heap->data[index];                                          \
                                                                                 \
        while (index < heap->size / 2) {                                         \
            size_t child = index * 2 + 1;                                        \
            if (child + 1 < heap->size &&                                        \
                Name##_before(heap, heap->data[child + 1], heap->data[child])) { \
                child++;                                                         \
            }                                                                    \
            if (!Name##_before(heap, heap->data[child], value))                  \
                break;                                                           \
            heap->data[index] = heap->data[child];                               \
            index = child;                                                       \
        }                                                                        \
        heap->data[index] = value;                                               \
    }                                                                            \
                                                                                 \
    struct Name *Name##_init(size_t capacity, bool min_heap) {                   \
        if (capacity > SIZE_MAX / sizeof(Type))                                  \
            return NULL;                                                         \
                                                                                 \
        struct Name *heap = malloc(sizeof(*heap));                               \
        if (!heap)                                                               \
            return NULL;                                                         \
                                                                                 \
        *heap = (struct Name){.capacity = capacity, .min_heap = min_heap};       \
        if (capacity > 0) {                                                      \
            heap->data = malloc(capacity * sizeof(*heap->data));                 \
            if (!heap->data) {                                                   \
                free(heap);                                                      \
                return NULL;                                                     \
            }                                                                    \
        }                                                                        \
        return heap;                                                             \
    }                                                                            \
                                                                                 \
    void Name##_free(struct Name *heap) {                                        \
        if (heap) {                                                              \
            free(heap->data);                                                    \
            free(heap);                                                          \
        }                                                                        \
    }                                                                            \
                                                                                 \
    /* Build in place after filling the first count entries of heap->data. */    \
    bool Name##_build(struct Name *heap, size_t count) {                         \
        if (count > heap->capacity)                                              \
            return false;                                                        \
        heap->size = count;                                                      \
                                                                                 \
        for (size_t i = count / 2; i > 0; i--)                                   \
            Name##_sift_down(heap, i - 1);                                       \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_push(struct Name *heap, Type value) {                            \
        if (heap->size == heap->capacity)                                        \
            return false;                                                        \
                                                                                 \
        size_t index = heap->size++;                                             \
        while (index > 0) {                                                      \
            size_t parent = (index - 1) / 2;                                     \
            if (!Name##_before(heap, value, heap->data[parent]))                 \
                break;                                                           \
            heap->data[index] = heap->data[parent];                              \
            index = parent;                                                      \
        }                                                                        \
        heap->data[index] = value;                                               \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_top(const struct Name *heap, Type *out) {                        \
        if (heap->size == 0)                                                     \
            return false;                                                        \
        *out = heap->data[0];                                                    \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_pop(struct Name *heap, Type *out) {                              \
        if (!Name##_top(heap, out))                                              \
            return false;                                                        \
        if (--heap->size > 0) {                                                  \
            heap->data[0] = heap->data[heap->size];                              \
            Name##_sift_down(heap, 0);                                           \
        }                                                                        \
        return true;                                                             \
    }

#ifndef HEAP_NO_DEFAULT
static int IntHeap_cmp(const void *a, const void *b) {
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;
    return (x > y) - (x < y);
}

HEAP_DEFINE(long long, IntHeap, IntHeap_cmp)
#endif
