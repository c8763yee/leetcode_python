#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define STACK_DEFINE(Type, Name)                                   \
    struct Name {                                                  \
        Type *data;                                                \
        size_t capacity;                                           \
        size_t size;                                               \
    };                                                             \
                                                                   \
    struct Name *Name##_init(size_t capacity) {                    \
        if (capacity > SIZE_MAX / sizeof(Type))                    \
            return NULL;                                           \
                                                                   \
        struct Name *stack = malloc(sizeof(*stack));               \
        if (!stack)                                                \
            return NULL;                                           \
                                                                   \
        *stack = (struct Name){.capacity = capacity};              \
        if (capacity > 0) {                                        \
            stack->data = malloc(capacity * sizeof(*stack->data)); \
            if (!stack->data) {                                    \
                free(stack);                                       \
                return NULL;                                       \
            }                                                      \
        }                                                          \
                                                                   \
        return stack;                                              \
    }                                                              \
                                                                   \
    void Name##_free(struct Name *stack) {                         \
        if (stack) {                                               \
            free(stack->data);                                     \
            free(stack);                                           \
        }                                                          \
    }                                                              \
                                                                   \
    bool Name##_push(struct Name *stack, Type value) {             \
        if (stack->size == stack->capacity)                        \
            return false;                                          \
        stack->data[stack->size++] = value;                        \
        return true;                                               \
    }                                                              \
                                                                   \
    bool Name##_top(const struct Name *stack, Type *out) {         \
        if (stack->size == 0)                                      \
            return false;                                          \
        *out = stack->data[stack->size - 1];                       \
        return true;                                               \
    }                                                              \
                                                                   \
    bool Name##_pop(struct Name *stack, Type *out) {               \
        if (!Name##_top(stack, out))                               \
            return false;                                          \
        stack->size--;                                             \
        return true;                                               \
    }

#ifndef STACK_NO_DEFAULT
STACK_DEFINE(int, IntStack)
#endif
