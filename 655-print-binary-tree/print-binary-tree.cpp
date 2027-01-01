class Solution {
public:
    vector<vector<string>> printTree(TreeNode* root) {
        function<int(TreeNode*)> height = [&](TreeNode* node) -> int {
            if (!node) return -1;
            return 1 + max(height(node->left), height(node->right));
        };
        int h = height(root);
        int rows = h + 1;
        int cols = (1 << rows) - 1;
        vector<vector<string>> ans(rows, vector<string>(cols, ""));

        function<void(TreeNode*, int, int)> place = [&](TreeNode* node, int r, int c) {
            if (!node) return;
            ans[r][c] = to_string(node->val);
            if (r == h) return;
            int offset = 1 << (h - r - 1);
            if (node->left) place(node->left, r + 1, c - offset);
            if (node->right) place(node->right, r + 1, c + offset);
        };

        place(root, 0, (cols - 1) / 2);
        return ans;
    }
};