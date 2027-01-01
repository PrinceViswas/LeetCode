class Solution {
public:
    int maxPathSum(TreeNode* root) {
        int best = INT_MIN;
        function<int(TreeNode*)> gain = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int l = max(0, gain(node->left));
            int r = max(0, gain(node->right));
            best = max(best, node->val + l + r);
            return node->val + max(l, r);
        };
        gain(root);
        return best;
    }
};