class Solution {
public:
    bool findTarget(TreeNode* root, int k) {
        unordered_set<int> seen;
        function<bool(TreeNode*)> dfs = [&](TreeNode* node) -> bool {
            if (!node) return false;
            if (seen.count(k - node->val)) return true;
            seen.insert(node->val);
            return dfs(node->left) || dfs(node->right);
        };
        return dfs(root);
    }
};