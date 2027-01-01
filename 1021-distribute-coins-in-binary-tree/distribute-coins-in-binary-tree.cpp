class Solution {
public:
    int distributeCoins(TreeNode* root) {
        int moves = 0;
        auto dfs = [&](auto& self, TreeNode* node) -> int {
            if (!node) return 0;
            int bal = node->val - 1 + self(self, node->left) + self(self, node->right);
            moves += abs(bal);
            return bal;
        };
        dfs(dfs, root);
        return moves;
    }
};