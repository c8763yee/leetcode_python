#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *data;
    size_t capacity;
    size_t size;
    size_t head;
} IntDeque;

IntDeque deque_init(int *buffer, size_t capacity) {
    return (IntDeque){.data = buffer, .capacity = capacity};
}

static size_t deque_index(const IntDeque *deque, size_t offset) {
    size_t until_wrap = deque->capacity - deque->head;
    return offset < until_wrap ? deque->head + offset : offset - until_wrap;
}

bool deque_push_back(IntDeque *deque, int value) {
    if (deque->size == deque->capacity)
        return false;
    deque->data[deque_index(deque, deque->size)] = value;
    deque->size++;
    return true;
}

bool deque_push_front(IntDeque *deque, int value) {
    if (deque->size == deque->capacity)
        return false;
    deque->head = deque->head == 0 ? deque->capacity - 1 : deque->head - 1;
    deque->data[deque->head] = value;
    deque->size++;
    return true;
}

bool deque_front(const IntDeque *deque, int *out) {
    if (deque->size == 0)
        return false;
    *out = deque->data[deque->head];
    return true;
}

bool deque_back(const IntDeque *deque, int *out) {
    if (deque->size == 0)
        return false;
    *out = deque->data[deque_index(deque, deque->size - 1)];
    return true;
}

bool deque_pop_front(IntDeque *deque, int *out) {
    if (!deque_front(deque, out))
        return false;
    deque->head = deque_index(deque, 1);
    deque->size--;
    return true;
}

bool deque_pop_back(IntDeque *deque, int *out) {
    if (!deque_back(deque, out))
        return false;
    deque->size--;
    return true;
}
