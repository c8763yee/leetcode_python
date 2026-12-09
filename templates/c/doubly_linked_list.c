#include <stdlib.h>

typedef struct DListNode {
    int value;
    struct DListNode *prev;
    struct DListNode *next;
} DListNode;

DListNode *dlist_init(void) {
    DListNode *sentinel = malloc(sizeof(*sentinel));
    if (!sentinel)
        return NULL;

    *sentinel = (DListNode){.prev = sentinel, .next = sentinel};
    return sentinel;
}

void dlist_insert_after(DListNode *position, DListNode *node) {
    node->prev = position;
    node->next = position->next;
    position->next->prev = node;
    position->next = node;
}

void dlist_remove(DListNode *node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = node;
    node->next = node;
}

void dlist_move_to_front(DListNode *sentinel, DListNode *node) {
    dlist_remove(node);
    dlist_insert_after(sentinel, node);
}
