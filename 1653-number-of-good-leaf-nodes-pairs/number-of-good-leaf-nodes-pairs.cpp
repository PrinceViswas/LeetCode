class Solution {
public:
    int countPairs(TreeNode* root, int distance) {
        int goodPairs = 0;

        auto dfs = [&](auto& self, TreeNode* node) -> vector<int> {
            if (!node) return {};
            if (!node->left && !node->right) return {1};

            vector<int> leftDists = self(self, node->left);
            vector<int> rightDists = self(self, node->right);

            for (int l : leftDists) {
                for (int r : rightDists) {
                    if (l + r <= distance) {
                        ++goodPairs;
                    }
                }
            }

            vector<int> res;
            res.reserve(leftDists.size() + rightDists.size());
            for (int d : leftDists) {
                if (d + 1 <= distance) res.push_back(d + 1);
            }
            for (int d : rightDists) {
                if (d + 1 <= distance) res.push_back(d + 1);
            }
            return res;
        };

        dfs(dfs, root);
        return goodPairs;
    }
};