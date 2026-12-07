#include <stdbool.h>
#include <stddef.h>

#define DEQUE_DEFINE(Type, Name, prefix)                                         \
    struct Name {                                                                \
        Type *data;                                                              \
        size_t capacity;                                                         \
        size_t size;                                                             \
        size_t head;                                                             \
    };                                                                           \
                                                                                 \
    struct Name prefix##_init(Type *buffer, size_t capacity) {                   \
        return (struct Name){.data = buffer, .capacity = capacity};              \
    }                                                                            \
                                                                                 \
    static size_t prefix##_index(const struct Name *deque, size_t offset) {      \
        size_t until_wrap = deque->capacity - deque->head;                       \
        return offset < until_wrap ? deque->head + offset : offset - until_wrap; \
    }                                                                            \
                                                                                 \
    bool prefix##_push_back(struct Name *deque, Type value) {                    \
        if (deque->size == deque->capacity)                                      \
            return false;                                                        \
        deque->data[prefix##_index(deque, deque->size)] = value;                 \
        deque->size++;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool prefix##_push_front(struct Name *deque, Type value) {                   \
        if (deque->size == deque->capacity)                                      \
            return false;                                                        \
        deque->head = deque->head == 0 ? deque->capacity - 1 : deque->head - 1;  \
        deque->data[deque->head] = value;                                        \
        deque->size++;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool prefix##_front(const struct Name *deque, Type *out) {                   \
        if (deque->size == 0)                                                    \
            return false;                                                        \
        *out = deque->data[deque->head];                                         \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool prefix##_back(const struct Name *deque, Type *out) {                    \
        if (deque->size == 0)                                                    \
            return false;                                                        \
        *out = deque->data[prefix##_index(deque, deque->size - 1)];              \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool prefix##_pop_front(struct Name *deque, Type *out) {                     \
        if (!prefix##_front(deque, out))                                         \
            return false;                                                        \
        deque->head = prefix##_index(deque, 1);                                  \
        deque->size--;                                                           \
        return true;                                                             \
    }                                                                            \
                                                                                 \
    bool prefix##_pop_back(struct Name *deque, Type *out) {                      \
        if (!prefix##_back(deque, out))                                          \
            return false;                                                        \
        deque->size--;                                                           \
        return true;                                                             \
    }

#ifndef DEQUE_NO_DEFAULT
DEQUE_DEFINE(int, IntDeque, deque)
#endif
