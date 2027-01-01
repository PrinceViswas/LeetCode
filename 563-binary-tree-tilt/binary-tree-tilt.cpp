class Solution {
public:
    int findTilt(TreeNode* root) {
        int tilt = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int l = dfs(node->left);
            int r = dfs(node->right);
            tilt += abs(l - r);
            return node->val + l + r;
        };
        dfs(root);
        return tilt;
    }
};