class Solution {
public:
    int countDominantNodes(TreeNode* root) {
        if (!root) return 0;
        int dominantCount = 0;

        auto dfs = [&](auto& self, TreeNode* node) -> long long {
            if (!node) return LLONG_MIN;
            long long leftMax = self(self, node->left);
            long long rightMax = self(self, node->right);
            long long subtreeMax = max({(long long)node->val, leftMax, rightMax});
            if (node->val == subtreeMax) {
                ++dominantCount;
            }
            return subtreeMax;
        };

        dfs(dfs, root);
        return dominantCount;
    }
};