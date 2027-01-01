class Solution {
public:
    TreeNode* convertBST(TreeNode* root) {
        int acc = 0;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (!node) return;
            dfs(node->right);
            acc += node->val;
            node->val = acc;
            dfs(node->left);
        };
        dfs(root);
        return root;
    }
};