class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int lh = height(node->left);
            int rh = height(node->right);
            best = max(best, lh + rh);
            return 1 + max(lh, rh);
        };
        height(root);
        return best;
    }
};