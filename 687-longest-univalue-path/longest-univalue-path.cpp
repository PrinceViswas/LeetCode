class Solution {
public:
    int longestUnivaluePath(TreeNode* root) {
        int best = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int l = dfs(node->left);
            int r = dfs(node->right);
            int lArm = (node->left && node->left->val == node->val) ? l + 1 : 0;
            int rArm = (node->right && node->right->val == node->val) ? r + 1 : 0;
            best = max(best, lArm + rArm);
            return max(lArm, rArm);
        };
        dfs(root);
        return best;
    }
};