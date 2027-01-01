class Solution {
public:
    int getMinimumDifference(TreeNode* root) {
        long long prev = -1;
        int best = INT_MAX;
        function<void(TreeNode*)> inorder = [&](TreeNode* node) {
            if (!node) return;
            inorder(node->left);
            if (prev != -1) {
                best = min(best, (int)(node->val - prev));
            }
            prev = node->val;
            inorder(node->right);
        };
        inorder(root);
        return best;
    }
};