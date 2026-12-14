#include <stdlib.h>

/* Name is the node type. The list uses a circular sentinel node. */
#define DLIST_DEFINE(Type, Name)                                          \
    struct Name {                                                         \
        Type value;                                                       \
        struct Name *prev;                                                \
        struct Name *next;                                                \
    };                                                                    \
                                                                          \
    struct Name *Name##_init(void) {                                      \
        struct Name *sentinel = malloc(sizeof(*sentinel));                \
        if (!sentinel)                                                    \
            return NULL;                                                  \
                                                                          \
        *sentinel = (struct Name){.prev = sentinel, .next = sentinel};    \
        return sentinel;                                                  \
    }                                                                     \
                                                                          \
    void Name##_insert_after(struct Name *position, struct Name *node) {  \
        node->prev = position;                                            \
        node->next = position->next;                                      \
        position->next->prev = node;                                      \
        position->next = node;                                            \
    }                                                                     \
                                                                          \
    void Name##_remove(struct Name *node) {                               \
        node->prev->next = node->next;                                    \
        node->next->prev = node->prev;                                    \
        node->prev = node;                                                \
        node->next = node;                                                \
    }                                                                     \
                                                                          \
    void Name##_move_to_front(struct Name *sentinel, struct Name *node) { \
        Name##_remove(node);                                              \
        Name##_insert_after(sentinel, node);                              \
    }

#ifndef DLIST_NO_DEFAULT
DLIST_DEFINE(int, DListNode)
#endif
