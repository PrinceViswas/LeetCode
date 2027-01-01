class Solution {
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        vector<tuple<int, int, int>> nodes;
        auto dfs = [&](auto& self, TreeNode* node, int r, int c) -> void {
            if (!node) return;
            nodes.emplace_back(c, r, node->val);
            self(self, node->left, r + 1, c - 1);
            self(self, node->right, r + 1, c + 1);
        };
        dfs(dfs, root, 0, 0);
        sort(nodes.begin(), nodes.end());

        vector<vector<int>> ans;
        for (const auto& [c, r, v] : nodes) {
            if (ans.empty() || get<0>(nodes[&v - &get<2>(nodes[0])]) != c) {
                // fallback below uses explicit index loop for clarity
            }
        }
        ans.clear();
        for (size_t i = 0; i < nodes.size(); ) {
            int col = get<0>(nodes[i]);
            vector<int> group;
            while (i < nodes.size() && get<0>(nodes[i]) == col) {
                group.push_back(get<2>(nodes[i]));
                ++i;
            }
            ans.push_back(move(group));
        }
        return ans;
    }
};