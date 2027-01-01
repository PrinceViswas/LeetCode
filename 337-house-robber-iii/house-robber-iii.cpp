class Solution {
public:
    int rob(TreeNode* root) {
        function<pair<int,int>(TreeNode*)> dfs = [&](TreeNode* node) -> pair<int,int> {
            if (!node) return {0, 0};
            auto [lRob, lSkip] = dfs(node->left);
            auto [rRob, rSkip] = dfs(node->right);
            int take = node->val + lSkip + rSkip;
            int leave = max(lRob, lSkip) + max(rRob, rSkip);
            return {take, leave};
        };
        auto [take, leave] = dfs(root);
        return max(take, leave);
    }
};