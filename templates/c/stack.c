#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t capacity;
    size_t size;
} IntStack;

IntStack *stack_init(size_t capacity) {
    if (capacity > SIZE_MAX / sizeof(int))
        return NULL;

    IntStack *stack = malloc(sizeof(*stack));
    if (!stack)
        return NULL;

    *stack = (IntStack){.capacity = capacity};
    if (capacity > 0) {
        stack->data = malloc(capacity * sizeof(*stack->data));
        if (!stack->data) {
            free(stack);
            return NULL;
        }
    }

    return stack;
}

void stack_free(IntStack *stack) {
    if (stack) {
        free(stack->data);
        free(stack);
    }
}

bool stack_push(IntStack *stack, int value) {
    if (stack->size == stack->capacity)
        return false;
    stack->data[stack->size++] = value;
    return true;
}

bool stack_top(const IntStack *stack, int *out) {
    if (stack->size == 0)
        return false;
    *out = stack->data[stack->size - 1];
    return true;
}

bool stack_pop(IntStack *stack, int *out) {
    if (!stack_top(stack, out))
        return false;
    stack->size--;
    return true;
}
