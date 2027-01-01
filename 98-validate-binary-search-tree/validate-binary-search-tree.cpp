class Solution {
public:
    bool isValidBST(TreeNode* root) {
        function<bool(TreeNode*, long long, long long)> dfs = [&](TreeNode* node, long long lo, long long hi) {
            if (!node) return true;
            if (node->val <= lo || node->val >= hi) return false;
            return dfs(node->left, lo, node->val) && dfs(node->right, node->val, hi);
        };
        return dfs(root, LLONG_MIN, LLONG_MAX);
    }
};