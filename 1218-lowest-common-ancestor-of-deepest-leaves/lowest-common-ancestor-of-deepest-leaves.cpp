class Solution {
public:
    TreeNode* lcaDeepestLeaves(TreeNode* root) {
        auto dfs = [&](auto& self, TreeNode* node) -> pair<int, TreeNode*> {
            if (!node) return {0, nullptr};
            auto [ld, ln] = self(self, node->left);
            auto [rd, rn] = self(self, node->right);
            if (ld > rd) return {ld + 1, ln};
            if (rd > ld) return {rd + 1, rn};
            return {ld + 1, node};
        };
        return dfs(dfs, root).second;
    }
};