class Solution {
public:
    int minCameraCover(TreeNode* root) {
        int cameras = 0;
        auto dfs = [&](auto& self, TreeNode* node) -> int {
            if (!node) return 2;
            int l = self(self, node->left);
            int r = self(self, node->right);
            if (l == 0 || r == 0) {
                ++cameras;
                return 1;
            }
            if (l == 1 || r == 1) return 2;
            return 0;
        };
        if (dfs(dfs, root) == 0) ++cameras;
        return cameras;
    }
};