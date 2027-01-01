class Solution {
public:
    int kthLargestPerfectSubtree(TreeNode* root, int k) {
        vector<int> sizes;

        auto dfs = [&](auto& self, TreeNode* node) -> pair<bool, int> {
            if (!node) return {true, 0};
            auto [lOk, lH] = self(self, node->left);
            auto [rOk, rH] = self(self, node->right);

            if (lOk && rOk && lH == rH) {
                int h = lH + 1;
                int sz = (1 << h) - 1;
                sizes.push_back(sz);
                return {true, h};
            }
            return {false, 0};
        };

        dfs(dfs, root);
        if (k > static_cast<int>(sizes.size())) return -1;

        sort(sizes.begin(), sizes.end(), greater<int>());
        return sizes[k - 1];
    }
};