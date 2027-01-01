class Solution {
public:
    bool isUnivalTree(TreeNode* root) {
        if (!root) return true;
        auto dfs = [&](auto& self, TreeNode* node) -> bool {
            if (!node) return true;
            if (node->val != root->val) return false;
            return self(self, node->left) && self(self, node->right);
        };
        return dfs(dfs, root);
    }
};