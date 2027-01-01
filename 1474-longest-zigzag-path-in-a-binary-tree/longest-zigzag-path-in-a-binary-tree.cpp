class Solution {
    int best = 0;
    void dfs(TreeNode* node, int goLeft, int goRight) {
        if (!node) return;
        best = max({best, goLeft, goRight});
        dfs(node->left, 0, goLeft + 1);
        dfs(node->right, goRight + 1, 0);
    }
public:
    int longestZigZag(TreeNode* root) {
        dfs(root, 0, 0);
        return best;
    }
};