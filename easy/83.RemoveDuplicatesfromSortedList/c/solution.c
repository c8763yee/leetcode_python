/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

void free_node(struct ListNode** Node) {
    struct ListNode* temp;
    for (; *Node; Node = &(*Node)->next) {
        temp = *Node;
        free(*Node);
    }
}
void removeDuplicates(struct ListNode** head) {
    if (!*head || !(*head)->next)
        return;

    struct ListNode **start = head, *end = (*head)->next, *temp;
    for (end; end; end = end->next) {
        if ((*start)->val == end->val) 
            {temp = *start;
            free(*start);
            *start = end;}
         else
            start = &(*start)->next;
    }
    return;
}
struct ListNode* deleteDuplicates(struct ListNode* head) {
    removeDuplicates(&head);
    return head;
}