#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define STACK_DEFINE(Type, Name, prefix)                           \
    typedef struct {                                               \
        Type *data;                                                \
        size_t capacity;                                           \
        size_t size;                                               \
    } Name;                                                        \
                                                                   \
    Name *prefix##_init(size_t capacity) {                         \
        if (capacity > SIZE_MAX / sizeof(Type))                    \
            return NULL;                                           \
                                                                   \
        Name *stack = malloc(sizeof(*stack));                      \
        if (!stack)                                                \
            return NULL;                                           \
                                                                   \
        *stack = (Name){.capacity = capacity};                     \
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
    void prefix##_free(Name *stack) {                              \
        if (stack) {                                               \
            free(stack->data);                                     \
            free(stack);                                           \
        }                                                          \
    }                                                              \
                                                                   \
    bool prefix##_push(Name *stack, Type value) {                  \
        if (stack->size == stack->capacity)                        \
            return false;                                          \
        stack->data[stack->size++] = value;                        \
        return true;                                               \
    }                                                              \
                                                                   \
    bool prefix##_top(const Name *stack, Type *out) {              \
        if (stack->size == 0)                                      \
            return false;                                          \
        *out = stack->data[stack->size - 1];                       \
        return true;                                               \
    }                                                              \
                                                                   \
    bool prefix##_pop(Name *stack, Type *out) {                    \
        if (!prefix##_top(stack, out))                             \
            return false;                                          \
        stack->size--;                                             \
        return true;                                               \
    }

STACK_DEFINE(int, IntStack, stack)
