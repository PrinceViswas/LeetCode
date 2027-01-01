class Solution {
public:
    int goodNodes(TreeNode* root) {
        auto dfs = [&](auto& self, TreeNode* node, int maxSoFar) -> int {
            if (!node) return 0;
            int good = (node->val >= maxSoFar) ? 1 : 0;
            int nextMax = max(maxSoFar, node->val);
            return good + self(self, node->left, nextMax) + self(self, node->right, nextMax);
        };
        return dfs(dfs, root, INT_MIN);
    }
};