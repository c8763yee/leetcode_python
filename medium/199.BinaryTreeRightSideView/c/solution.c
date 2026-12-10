/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

#define DEQUE_DEFINE(Type, Name)                                               \
    struct Name {                                                              \
        Type* data;                                                            \
        size_t capacity;                                                       \
        size_t size;                                                           \
        size_t head;                                                           \
    };                                                                         \
                                                                               \
    struct Name* Name##_init(size_t capacity) {                                \
        if (capacity > SIZE_MAX / sizeof(Type))                                \
            return NULL;                                                       \
                                                                               \
        struct Name* deque = malloc(sizeof(*deque));                           \
        if (!deque)                                                            \
            return NULL;                                                       \
                                                                               \
        *deque = (struct Name){.capacity = capacity};                          \
        if (capacity > 0) {                                                    \
            deque->data = malloc(capacity * sizeof(*deque->data));             \
            if (!deque->data) {                                                \
                free(deque);                                                   \
                return NULL;                                                   \
            }                                                                  \
        }                                                                      \
        return deque;                                                          \
    }                                                                          \
                                                                               \
    void Name##_free(struct Name* deque) {                                     \
        if (deque) {                                                           \
            free(deque->data);                                                 \
            free(deque);                                                       \
        }                                                                      \
    }                                                                          \
                                                                               \
    static size_t Name##_index(const struct Name* deque, size_t offset) {      \
        size_t until_wrap = deque->capacity - deque->head;                     \
        return offset < until_wrap ? deque->head + offset                      \
                                   : offset - until_wrap;                      \
    }                                                                          \
                                                                               \
    bool Name##_push_back(struct Name* deque, Type value) {                    \
        if (deque->size == deque->capacity)                                    \
            return false;                                                      \
        deque->data[Name##_index(deque, deque->size)] = value;                 \
        deque->size++;                                                         \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_push_front(struct Name* deque, Type value) {                   \
        if (deque->size == deque->capacity)                                    \
            return false;                                                      \
        deque->head =                                                          \
            deque->head == 0 ? deque->capacity - 1 : deque->head - 1;          \
        deque->data[deque->head] = value;                                      \
        deque->size++;                                                         \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_front(const struct Name* deque, Type* out) {                   \
        if (deque->size == 0)                                                  \
            return false;                                                      \
        *out = deque->data[deque->head];                                       \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_back(const struct Name* deque, Type* out) {                    \
        if (deque->size == 0)                                                  \
            return false;                                                      \
        *out = deque->data[Name##_index(deque, deque->size - 1)];              \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_pop_front(struct Name* deque, Type* out) {                     \
        if (!Name##_front(deque, out))                                         \
            return false;                                                      \
        deque->head = Name##_index(deque, 1);                                  \
        deque->size--;                                                         \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_pop_back(struct Name* deque, Type* out) {                      \
        if (!Name##_back(deque, out))                                          \
            return false;                                                      \
        deque->size--;                                                         \
        return true;                                                           \
    }

#define VECTOR_DEFINE(Type, Name)                                              \
    struct Name {                                                              \
        Type* data;                                                            \
        size_t size;                                                           \
        size_t capacity;                                                       \
    };                                                                         \
                                                                               \
    struct Name* Name##_init(void) {                                           \
        struct Name* vector = malloc(sizeof(*vector));                         \
        if (!vector)                                                           \
            return NULL;                                                       \
                                                                               \
        *vector = (struct Name){0};                                            \
        return vector;                                                         \
    }                                                                          \
                                                                               \
    bool Name##_reserve(struct Name* vector, size_t capacity) {                \
        if (capacity <= vector->capacity)                                      \
            return true;                                                       \
        if (capacity > SIZE_MAX / sizeof(*vector->data))                       \
            return false;                                                      \
                                                                               \
        Type* data = realloc(vector->data, capacity * sizeof(*vector->data));  \
        if (!data)                                                             \
            return false;                                                      \
                                                                               \
        vector->data = data;                                                   \
        vector->capacity = capacity;                                           \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_push(struct Name* vector, Type value) {                        \
        if (vector->size == vector->capacity) {                                \
            size_t limit = SIZE_MAX / sizeof(*vector->data);                   \
            size_t capacity = vector->capacity ? vector->capacity : 1;         \
                                                                               \
            if (vector->capacity) {                                            \
                capacity = capacity > limit / 2 ? limit : capacity * 2;        \
            }                                                                  \
            if (capacity == vector->capacity ||                                \
                !Name##_reserve(vector, capacity))                             \
                return false;                                                  \
        }                                                                      \
                                                                               \
        vector->data[vector->size++] = value;                                  \
        return true;                                                           \
    }                                                                          \
                                                                               \
    bool Name##_pop(struct Name* vector, Type* out) {                          \
        if (vector->size == 0)                                                 \
            return false;                                                      \
        *out = vector->data[--vector->size];                                   \
        return true;                                                           \
    }                                                                          \
                                                                               \
    void Name##_destroy(struct Name* vector) {                                 \
        if (vector) {                                                          \
            free(vector->data);                                                \
            free(vector);                                                      \
        }                                                                      \
    }

VECTOR_DEFINE(int, vector)
DEQUE_DEFINE(struct TreeNode*, deque)

int* rightSideView(struct TreeNode* root, int* returnSize) {
    *returnSize = 0;
    if (!root)
        return NULL;

    int* ret = NULL;
    struct deque* q = deque_init(100);
    struct deque* temp;

    struct TreeNode* top;

    struct vector* v = vector_init();

    if (!q  || !v)
        goto end;

    deque_push_back(q, root);

    /* TODO: BFS traversal */
    while (deque_front(q, &top)) {
        size_t size = q->size;
        for (int i = 0; i < size; i++) {
            deque_pop_front(q, &top);
            if (top->left)
                deque_push_back(q, top->left);
            if (top->right)
                deque_push_back(q, top->right);
            if (i + 1 == size)
                vector_push(v, top->val);
        }
    }

    *returnSize = v->size;

    ret = v->data;
    v->data = NULL;
end:
    deque_free(q);
    vector_destroy(v);

    return ret;
}