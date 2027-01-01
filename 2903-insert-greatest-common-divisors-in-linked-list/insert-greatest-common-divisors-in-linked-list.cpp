class Solution {
public:
    ListNode* insertGreatestCommonDivisors(ListNode* head) {
        ListNode* curr = head;
        while (curr && curr->next) {
            int g = std::gcd(curr->val, curr->next->val);
            ListNode* node = new ListNode(g, curr->next);
            curr->next = node;
            curr = node->next;
        }
        return head;
    }
};