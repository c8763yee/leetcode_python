/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

// void p(struct ListNode *a){
//     for (struct ListNode *tmp = a;tmp;tmp = tmp->next){
//         printf("%d ->", tmp->val);
//     }
//     printf("END\n");
// }
int max(int a, int b){
    return a ^ ((a ^ b) & -(a < b));
}
struct ListNode* reverse(struct ListNode *head){
    struct ListNode *prev= NULL, *next = head->next, *cur = head;
    while(cur){
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}
int pairSum(struct ListNode* head) {
    struct ListNode *fast = head;
    struct ListNode *slow = head;
    while(fast && fast->next){
        fast = fast->next->next;
        slow = slow->next;
    }

    // p(slow);
    slow = reverse(slow);
    // p(head);
    // p(slow);
    int twin = 0;
    while(slow){
        twin = max(twin, slow->val + head->val);
        slow=slow->next;
        head=head->next;
    }
    return twin;
}