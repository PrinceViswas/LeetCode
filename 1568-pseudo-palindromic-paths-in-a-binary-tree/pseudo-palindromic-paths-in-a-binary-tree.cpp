class Solution {
public:
    int pseudoPalindromicPaths(TreeNode* root) {
        auto dfs = [&](auto& self, TreeNode* node, int mask) -> int {
            if (!node) return 0;
            mask ^= (1 << node->val);
            if (!node->left && !node->right) {
                return (mask & (mask - 1)) == 0 ? 1 : 0;
            }
            return self(self, node->left, mask) + self(self, node->right, mask);
        };
        return dfs(dfs, root, 0);
    }
};