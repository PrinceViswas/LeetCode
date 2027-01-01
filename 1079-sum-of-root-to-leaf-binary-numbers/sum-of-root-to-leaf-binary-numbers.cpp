class Solution {
public:
    int sumRootToLeaf(TreeNode* root) {
        auto dfs = [&](auto& self, TreeNode* node, int cur) -> int {
            if (!node) return 0;
            cur = (cur << 1) | node->val;
            if (!node->left && !node->right) return cur;
            return self(self, node->left, cur) + self(self, node->right, cur);
        };
        return dfs(dfs, root, 0);
    }
};