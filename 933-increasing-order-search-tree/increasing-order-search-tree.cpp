class Solution {
public:
    TreeNode* increasingBST(TreeNode* root) {
        TreeNode dummy(0);
        TreeNode* tail = &dummy;
        auto dfs = [&](auto& self, TreeNode* node) -> void {
            if (!node) return;
            self(self, node->left);
            node->left = nullptr;
            tail->right = node;
            tail = node;
            self(self, node->right);
        };
        dfs(dfs, root);
        return dummy.right;
    }
};