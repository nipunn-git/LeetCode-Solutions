#include <stdlib.h>

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

static int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

struct ListNode* insertGreatestCommonDivisors(struct ListNode* head) {
    if (!head || !head->next) {
        return head;
    }

    struct ListNode* curr = head;
    while (curr && curr->next) {
        struct ListNode* nxt = curr->next;

        struct ListNode* gcd_node = (struct ListNode*)malloc(sizeof(struct ListNode));
        if (!gcd_node) {
            return head;
        }
        gcd_node->val = gcd(curr->val, nxt->val);
        gcd_node->next = nxt;
        curr->next = gcd_node;

        curr = nxt;
    }

    return head;
}