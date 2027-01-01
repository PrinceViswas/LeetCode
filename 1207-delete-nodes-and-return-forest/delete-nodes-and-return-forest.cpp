class Solution {
public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        unordered_set<int> del(to_delete.begin(), to_delete.end());
        vector<TreeNode*> forest;
        auto dfs = [&](auto& self, TreeNode* node, bool isRoot) -> TreeNode* {
            if (!node) return nullptr;
            bool deleted = del.count(node->val) > 0;
            if (!deleted && isRoot) forest.push_back(node);
            node->left = self(self, node->left, deleted);
            node->right = self(self, node->right, deleted);
            return deleted ? nullptr : node;
        };
        dfs(dfs, root, true);
        return forest;
    }
};