class Solution {
public:
    int sumOfLeftLeaves(TreeNode* root) {
        function<int(TreeNode*, bool)> dfs = [&](TreeNode* node, bool isLeft) -> int {
            if (!node) return 0;
            if (!node->left && !node->right) return isLeft ? node->val : 0;
            return dfs(node->left, true) + dfs(node->right, false);
        };
        return dfs(root, false);
    }
};