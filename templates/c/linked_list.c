#include <stddef.h>

/* LeetCode 提供 struct ListNode。本機測試時可在此檔前定義，
 * 或編譯時加上 -DLC_LOCAL_NODES。
 */
#ifdef LC_LOCAL_NODES
struct ListNode {
    int val;
    struct ListNode *next;
};
#endif

/* Node must have val and next members. */
#define LIST_DEFINE(Node, Name)                   \
    Node *Name##_reverse(Node *head) {            \
        Node *prev = NULL;                        \
                                                  \
        while (head) {                            \
            Node *next = head->next;              \
            head->next = prev;                    \
            prev = head;                          \
            head = next;                          \
        }                                         \
        return prev;                              \
    }                                             \
                                                  \
    Node *Name##_middle(Node *head) {             \
        Node *slow = head;                        \
        Node *fast = head;                        \
                                                  \
        while (fast && fast->next) {              \
            slow = slow->next;                    \
            fast = fast->next->next;              \
        }                                         \
        return slow;                              \
    }                                             \
                                                  \
    Node *Name##_merge_sorted(Node *a, Node *b) { \
        Node dummy = {0};                         \
        Node *tail = &dummy;                      \
                                                  \
        while (a && b) {                          \
            if (a->val <= b->val) {               \
                tail->next = a;                   \
                a = a->next;                      \
            } else {                              \
                tail->next = b;                   \
                b = b->next;                      \
            }                                     \
            tail = tail->next;                    \
        }                                         \
        tail->next = a ? a : b;                   \
        return dummy.next;                        \
    }

#ifndef LIST_NO_DEFAULT
LIST_DEFINE(struct ListNode, List)
#endif
