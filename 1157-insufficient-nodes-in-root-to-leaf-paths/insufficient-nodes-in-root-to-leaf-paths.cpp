class Solution {
public:
    TreeNode* sufficientSubset(TreeNode* root, int limit) {
        auto dfs = [&](auto& self, TreeNode* node, long long sum) -> TreeNode* {
            if (!node) return nullptr;
            sum += node->val;
            if (!node->left && !node->right) {
                return sum >= limit ? node : nullptr;
            }
            node->left = self(self, node->left, sum);
            node->right = self(self, node->right, sum);
            return (node->left || node->right) ? node : nullptr;
        };
        return dfs(dfs, root, 0);
    }
};