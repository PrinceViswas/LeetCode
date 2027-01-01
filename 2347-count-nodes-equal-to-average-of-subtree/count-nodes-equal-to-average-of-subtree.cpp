class Solution {
public:
    int averageOfSubtree(TreeNode* root) {
        int ans = 0;
        auto dfs = [&](auto& self, TreeNode* node) -> pair<long long, int> {
            if (!node) return {0, 0};
            auto [lSum, lCnt] = self(self, node->left);
            auto [rSum, rCnt] = self(self, node->right);
            long long sum = lSum + rSum + node->val;
            int cnt = lCnt + rCnt + 1;
            if (sum / cnt == node->val) ++ans;
            return {sum, cnt};
        };
        dfs(dfs, root);
        return ans;
    }
};