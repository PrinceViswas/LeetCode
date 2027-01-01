class Solution {
public:
    bool isBalanced(TreeNode* root) {
        function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int lh = height(node->left);
            if (lh == -1) return -1;
            int rh = height(node->right);
            if (rh == -1) return -1;
            if (abs(lh - rh) > 1) return -1;
            return 1 + max(lh, rh);
        };
        return height(root) != -1;
    }
};