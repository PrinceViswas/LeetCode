class Solution {
    bool match(TreeNode* node, ListNode* cur) {
        if (!cur) return true;
        if (!node || node->val != cur->val) return false;
        return match(node->left, cur->next) || match(node->right, cur->next);
    }
public:
    bool isSubPath(ListNode* head, TreeNode* root) {
        if (!root) return false;
        return match(root, head) || isSubPath(head, root->left) || isSubPath(head, root->right);
    }
};