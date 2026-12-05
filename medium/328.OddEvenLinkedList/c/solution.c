/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

struct ListNode* oddEvenList(struct ListNode* head) {
    if (head == NULL) return head;
    struct ListNode *even = NULL,*cur, **ind, **even_ind;
    
    for (ind = &(head->next), even_ind = &even; *ind; ) {
        *even_ind = *ind;
        *ind = (*ind)->next;
        (*even_ind)->next = NULL;
        even_ind = &(*even_ind)->next;
        
        if (*ind) ind = &(*ind)->next;
    }
    *ind = even;
    return head;
}