class Solution {
public:
    vector<int> flipMatchVoyage(TreeNode* root, vector<int>& voyage) {
        vector<int> flips;
        int idx = 0;
        auto dfs = [&](auto& self, TreeNode* node) -> bool {
            if (!node) return true;
            if (node->val != voyage[idx++]) return false;
            if (node->left && idx < static_cast<int>(voyage.size()) && node->left->val != voyage[idx]) {
                flips.push_back(node->val);
                swap(node->left, node->right);
            }
            return self(self, node->left) && self(self, node->right);
        };
        if (!dfs(dfs, root)) return {-1};
        return flips;
    }
};