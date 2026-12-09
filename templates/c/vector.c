#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define VECTOR_DEFINE(Type, Name)                                                    \
    struct Name {                                                                    \
        Type *data;                                                                  \
        size_t size;                                                                 \
        size_t capacity;                                                             \
    };                                                                               \
                                                                                     \
    struct Name *Name##_init(void) {                                                 \
        struct Name *vector = malloc(sizeof(*vector));                               \
        if (!vector)                                                                 \
            return NULL;                                                             \
                                                                                     \
        *vector = (struct Name){0};                                                   \
        return vector;                                                               \
    }                                                                                \
                                                                                     \
    bool Name##_reserve(struct Name *vector, size_t capacity) {                      \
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
    bool Name##_push(struct Name *vector, Type value) {                              \
        if (vector->size == vector->capacity) {                                      \
            size_t limit = SIZE_MAX / sizeof(*vector->data);                         \
            size_t capacity = vector->capacity ? vector->capacity : 1;               \
                                                                                     \
            if (vector->capacity) {                                                  \
                capacity = capacity > limit / 2 ? limit : capacity * 2;              \
            }                                                                        \
            if (capacity == vector->capacity || !Name##_reserve(vector, capacity))   \
                return false;                                                        \
        }                                                                            \
                                                                                     \
        vector->data[vector->size++] = value;                                        \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    bool Name##_pop(struct Name *vector, Type *out) {                                \
        if (vector->size == 0)                                                       \
            return false;                                                            \
        *out = vector->data[--vector->size];                                         \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    void Name##_destroy(struct Name *vector) {                                       \
        if (vector) {                                                                \
            free(vector->data);                                                      \
            free(vector);                                                            \
        }                                                                            \
    }

#ifndef VECTOR_NO_DEFAULT
VECTOR_DEFINE(int, IntVector)
#endif
