class Solution {
public:
    string smallestFromLeaf(TreeNode* root) {
        string best;
        auto dfs = [&](auto& self, TreeNode* node, string cur) -> void {
            if (!node) return;
            cur.push_back(static_cast<char>('a' + node->val));
            if (!node->left && !node->right) {
                string cand = cur;
                reverse(cand.begin(), cand.end());
                if (best.empty() || cand < best) best = cand;
                return;
            }
            self(self, node->left, cur);
            self(self, node->right, cur);
        };
        dfs(dfs, root, "");
        return best;
    }
};