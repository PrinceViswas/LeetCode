class Solution {
public:
    void flatten(TreeNode* root) {
        TreeNode* prev = nullptr;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (!node) return;
            dfs(node->right);
            dfs(node->left);
            node->right = prev;
            node->left = nullptr;
            prev = node;
        };
        dfs(root);
    }
};