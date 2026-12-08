/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

void removeALlDuplicates(struct ListNode** head) {
    if (!*head || !(*head)->next)
        return;

    bool duplicated = false;
    struct ListNode **start = head, *end = (*head)->next;
    for (end; end||duplicated; end = end->next) {
        duplicated = end && (*start)->val == end->val || duplicated;
        if (duplicated){
            duplicated = end&&(*start)->val == end->val;
            free(*start);
            *start = end;
            if (end == NULL) break;
        }
        else{
            start = &(*start)->next;
        }
    }

    return;
}
struct ListNode* deleteDuplicates(struct ListNode* head) {
    removeALlDuplicates(&head);
    return head;
}