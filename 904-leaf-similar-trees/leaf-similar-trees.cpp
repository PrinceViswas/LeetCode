class Solution {
public:
    bool leafSimilar(TreeNode* root1, TreeNode* root2) {
        auto collect = [&](TreeNode* root) {
            vector<int> leaves;
            function<void(TreeNode*)> dfs = [&](TreeNode* node) {
                if (!node) return;
                if (!node->left && !node->right) {
                    leaves.push_back(node->val);
                    return;
                }
                dfs(node->left);
                dfs(node->right);
            };
            dfs(root);
            return leaves;
        };
        return collect(root1) == collect(root2);
    }
};