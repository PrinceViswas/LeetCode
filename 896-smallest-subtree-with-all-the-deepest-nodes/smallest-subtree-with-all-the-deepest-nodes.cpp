class Solution {
public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        function<pair<int, TreeNode*>(TreeNode*)> dfs = [&](TreeNode* node) -> pair<int, TreeNode*> {
            if (!node) return {0, nullptr};
            auto [ld, ln] = dfs(node->left);
            auto [rd, rn] = dfs(node->right);
            if (ld > rd) return {ld + 1, ln};
            if (rd > ld) return {rd + 1, rn};
            return {ld + 1, node};
        };
        return dfs(root).second;
    }
};