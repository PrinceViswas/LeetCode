class Solution {
public:
    TreeNode* addOneRow(TreeNode* root, int val, int depth) {
        if (depth == 1) {
            return new TreeNode(val, root, nullptr);
        }
        function<void(TreeNode*, int)> dfs = [&](TreeNode* node, int d) {
            if (!node) return;
            if (d == depth - 1) {
                node->left = new TreeNode(val, node->left, nullptr);
                node->right = new TreeNode(val, nullptr, node->right);
                return;
            }
            dfs(node->left, d + 1);
            dfs(node->right, d + 1);
        };
        dfs(root, 1);
        return root;
    }
};