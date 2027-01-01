class Solution {
public:
    bool isCousins(TreeNode* root, int x, int y) {
        int dx = -1, dy = -1;
        TreeNode *px = nullptr, *py = nullptr;
        auto dfs = [&](auto& self, TreeNode* node, TreeNode* parent, int depth) -> void {
            if (!node) return;
            if (node->val == x) { dx = depth; px = parent; }
            if (node->val == y) { dy = depth; py = parent; }
            self(self, node->left, node, depth + 1);
            self(self, node->right, node, depth + 1);
        };
        dfs(dfs, root, nullptr, 0);
        return dx != -1 && dx == dy && px != py;
    }
};