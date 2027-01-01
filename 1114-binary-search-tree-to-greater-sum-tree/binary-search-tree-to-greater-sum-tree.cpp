class Solution {
public:
    TreeNode* bstToGst(TreeNode* root) {
        int acc = 0;
        auto dfs = [&](auto& self, TreeNode* node) -> void {
            if (!node) return;
            self(self, node->right);
            acc += node->val;
            node->val = acc;
            self(self, node->left);
        };
        dfs(dfs, root);
        return root;
    }
};