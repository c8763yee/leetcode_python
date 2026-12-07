#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define VECTOR_DEFINE(Type, Name, prefix)                                            \
    typedef struct {                                                                 \
        Type *data;                                                                  \
        size_t size;                                                                 \
        size_t capacity;                                                             \
    } Name;                                                                          \
                                                                                     \
    Name prefix##_init(void) {                                                       \
        return (Name){0};                                                            \
    }                                                                                \
                                                                                     \
    bool prefix##_reserve(Name *vector, size_t capacity) {                           \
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
    bool prefix##_push(Name *vector, Type value) {                                   \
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
    bool prefix##_pop(Name *vector, Type *out) {                                     \
        if (vector->size == 0)                                                       \
            return false;                                                            \
        *out = vector->data[--vector->size];                                         \
        return true;                                                                 \
    }                                                                                \
                                                                                     \
    void prefix##_destroy(Name *vector) {                                            \
        free(vector->data);                                                          \
        *vector = (Name){0};                                                         \
    }

VECTOR_DEFINE(int, IntVector, vector)
