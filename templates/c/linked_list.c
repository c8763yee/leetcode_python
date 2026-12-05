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

struct ListNode *list_reverse(struct ListNode *head) {
    struct ListNode *prev = NULL;

    while (head) {
        struct ListNode *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

struct ListNode *list_middle(struct ListNode *head) {
    struct ListNode *slow = head;
    struct ListNode *fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

struct ListNode *list_merge_sorted(struct ListNode *a, struct ListNode *b) {
    struct ListNode dummy = {0};
    struct ListNode *tail = &dummy;

    while (a && b) {
        if (a->val <= b->val) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = a ? a : b;
    return dummy.next;
}
