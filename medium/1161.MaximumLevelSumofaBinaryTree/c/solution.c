/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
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

DEQUE_DEFINE(struct TreeNode*, deque)
int maxLevelSum(struct TreeNode* root) {
    struct deque* q = deque_init(4096);
    struct TreeNode *node;
    
    int max_sum = INT_MIN;
    int max_index = -1;
    
    deque_push_back(q, root);
    for  (int i=1;q->size;i++) {
        int sum = 0;
        size_t size = q->size;
        for (int i = 0; i < size; i++) {
            deque_pop_front(q, &node);
            if (node->left) deque_push_back(q, node->left);
            if (node->right) deque_push_back(q, node->right);

            sum += node->val;
        }
        if (sum > max_sum){
            max_index = i;
            max_sum = sum;
        }
    }
    return max_index;
}