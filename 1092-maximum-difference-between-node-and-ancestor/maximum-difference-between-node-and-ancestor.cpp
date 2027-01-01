class Solution {
public:
    int maxAncestorDiff(TreeNode* root) {
        if (!root) return 0;
        int best = 0;

        auto dfs = [&](auto& self, TreeNode* node, int curMin, int curMax) -> void {
            if (!node) return;
            best = max({best, abs(node->val - curMin), abs(node->val - curMax)});
            curMin = min(curMin, node->val);
            curMax = max(curMax, node->val);
            self(self, node->left, curMin, curMax);
            self(self, node->right, curMin, curMax);
        };

        dfs(dfs, root, root->val, root->val);
        return best;
    }
};