#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define DEQUE_DEFINE(Type, Name)                                                 \
    struct Name {                                                                \
        Type *data;                                                              \
        size_t capacity;                                                         \
        size_t size;                                                             \
        size_t head;                                                             \
    };                                                                           \
                                                                                 \
    struct Name *Name##_init(size_t capacity) {                                  \
        if (capacity > SIZE_MAX / sizeof(Type))                                  \
            return NULL;                                                         \
                                                                                 \
        struct Name *deque = malloc(sizeof(*deque));                             \
        if (!deque)                                                              \
            return NULL;                                                         \
                                                                                 \
        *deque = (struct Name){.capacity = capacity};                             \
        if (capacity > 0) {                                                      \
            deque->data = malloc(capacity * sizeof(*deque->data));               \
            if (!deque->data) {                                                  \
                free(deque);                                                     \
                return NULL;                                                     \
            }                                                                    \
        }                                                                        \
        return deque;                                                            \
    }                                                                            \
                                                                                 \
    void Name##_free(struct Name *deque) {                                       \
        if (deque) {                                                             \
            free(deque->data);                                                   \
            free(deque);                                                         \
        }                                                                        \
    }                                                                            \
                                                                                 \
    static size_t Name##_index(const struct Name *deque, size_t offset) {        \
        size_t until_wrap = deque->capacity - deque->head;                       \
        return offset < until_wrap ? deque->head + offset : offset - until_wrap; \
    }                                                                            \
                                                                                 \
    bool Name##_push_back(struct Name *deque, Type value) {                      \
        if (deque->size == deque->capacity)                                      \
            return false;                                                        \
        deque->data[Name##_index(deque, deque->size)] = value;                   \
        deque->size++;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_push_front(struct Name *deque, Type value) {                     \
        if (deque->size == deque->capacity)                                      \
            return false;                                                        \
        deque->head = deque->head == 0 ? deque->capacity - 1 : deque->head - 1;  \
        deque->data[deque->head] = value;                                        \
        deque->size++;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_front(const struct Name *deque, Type *out) {                     \
        if (deque->size == 0)                                                    \
            return false;                                                        \
        *out = deque->data[deque->head];                                         \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_back(const struct Name *deque, Type *out) {                      \
        if (deque->size == 0)                                                    \
            return false;                                                        \
        *out = deque->data[Name##_index(deque, deque->size - 1)];                \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_pop_front(struct Name *deque, Type *out) {                       \
        if (!Name##_front(deque, out))                                           \
            return false;                                                        \
        deque->head = Name##_index(deque, 1);                                    \
        deque->size--;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool Name##_pop_back(struct Name *deque, Type *out) {                        \
        if (!Name##_back(deque, out))                                            \
            return false;                                                        \
        deque->size--;                                                           \
        return true;                                                             \
    }

#ifndef DEQUE_NO_DEFAULT
DEQUE_DEFINE(int, IntDeque)
#endif
