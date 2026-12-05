#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} IntVector;

IntVector vector_init(void) {
    return (IntVector){0};
}

bool vector_reserve(IntVector *vector, size_t capacity) {
    if (capacity <= vector->capacity)
        return true;
    if (capacity > SIZE_MAX / sizeof(*vector->data))
        return false;

    int *data = realloc(vector->data, capacity * sizeof(*vector->data));
    if (!data)
        return false;

    vector->data = data;
    vector->capacity = capacity;
    return true;
}

bool vector_push(IntVector *vector, int value) {
    if (vector->size == vector->capacity) {
        size_t limit = SIZE_MAX / sizeof(*vector->data);
        size_t capacity = vector->capacity ? vector->capacity : 1;

        if (vector->capacity) {
            capacity = capacity > limit / 2 ? limit : capacity * 2;
        }
        if (capacity == vector->capacity || !vector_reserve(vector, capacity))
            return false;
    }

    vector->data[vector->size++] = value;
    return true;
}

bool vector_pop(IntVector *vector, int *out) {
    if (vector->size == 0)
        return false;
    *out = vector->data[--vector->size];
    return true;
}

void vector_destroy(IntVector *vector) {
    free(vector->data);
    *vector = (IntVector){0};
}
