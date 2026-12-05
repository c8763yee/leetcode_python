/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* removeNthFromEnd(struct ListNode* head, int n) {
    struct ListNode **fast = &head, **slow = &head;
    for (int i = 0; i < n; i++) {
        fast = &(*fast)->next;
        if (*fast == NULL && i != n-1)
            return NULL;
    }
    for (; *fast; fast = &(*fast)->next, slow = &(*slow)->next)
        ;
    *slow = (*slow)->next;
    return head;
}