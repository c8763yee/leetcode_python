#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define VECTOR_DEFINE(Type, Name, prefix)                                            \
    struct Name {                                                                    \
        Type *data;                                                                  \
        size_t size;                                                                 \
        size_t capacity;                                                             \
    };                                                                               \
                                                                                     \
    struct Name prefix##_init(void) {                                                \
        return (struct Name){0};                                                     \
    }                                                                                \
                                                                                     \
    bool prefix##_reserve(struct Name *vector, size_t capacity) {                    \
        if (capacity <= vector->capacity)                                            \
            return true;                                                             \
        if (capacity > SIZE_MAX / sizeof(*vector->data))                             \
            return false;                                                            \
                                                                                     \
        Type *data = realloc(vector->data, capacity * sizeof(*vector->data));        \
        if (!data)                                                                   \
            return false;                                                            \
                                                                                     \
        vector->data = data;                                                         \
        vector->capacity = capacity;                                                 \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    bool prefix##_push(struct Name *vector, Type value) {                            \
        if (vector->size == vector->capacity) {                                      \
            size_t limit = SIZE_MAX / sizeof(*vector->data);                         \
            size_t capacity = vector->capacity ? vector->capacity : 1;               \
                                                                                     \
            if (vector->capacity) {                                                  \
                capacity = capacity > limit / 2 ? limit : capacity * 2;              \
            }                                                                        \
            if (capacity == vector->capacity || !prefix##_reserve(vector, capacity)) \
                return false;                                                        \
        }                                                                            \
                                                                                     \
        vector->data[vector->size++] = value;                                        \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    bool prefix##_pop(struct Name *vector, Type *out) {                              \
        if (vector->size == 0)                                                       \
            return false;                                                            \
        *out = vector->data[--vector->size];                                         \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    void prefix##_destroy(struct Name *vector) {                                     \
        free(vector->data);                                                          \
        *vector = (struct Name){0};                                                  \
    }

#ifndef VECTOR_NO_DEFAULT
VECTOR_DEFINE(int, IntVector, vector)
#endif
