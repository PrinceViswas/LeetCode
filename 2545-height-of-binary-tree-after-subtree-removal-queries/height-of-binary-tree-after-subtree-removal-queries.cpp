class Solution {
public:
    vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
        unordered_map<int, int> depth, height;

        auto dfsHeight = [&](auto& self, TreeNode* node, int d) -> int {
            if (!node) return -1;
            depth[node->val] = d;
            int lh = self(self, node->left, d + 1);
            int rh = self(self, node->right, d + 1);
            int h = 1 + max(lh, rh);
            height[node->val] = h;
            return h;
        };
        dfsHeight(dfsHeight, root, 0);

        unordered_map<int, int> removedHeight;
        auto dfsRemove = [&](auto& self, TreeNode* node, int bestWithout) -> void {
            if (!node) return;
            removedHeight[node->val] = bestWithout;
            int d = depth[node->val];

            if (node->left) {
                int alt = node->right ? (d + 1 + height[node->right->val]) : d;
                self(self, node->left, max(bestWithout, alt));
            }
            if (node->right) {
                int alt = node->left ? (d + 1 + height[node->left->val]) : d;
                self(self, node->right, max(bestWithout, alt));
            }
        };
        dfsRemove(dfsRemove, root, 0);

        vector<int> ans;
        ans.reserve(queries.size());
        for (int q : queries) {
            ans.push_back(removedHeight[q]);
        }
        return ans;
    }
};