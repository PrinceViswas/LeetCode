class Solution {
public:
    bool btreeGameWinningMove(TreeNode* root, int n, int x) {
        int leftCnt = 0, rightCnt = 0;

        auto countNodes = [&](auto& self, TreeNode* node) -> int {
            if (!node) return 0;
            int l = self(self, node->left);
            int r = self(self, node->right);
            if (node->val == x) {
                leftCnt = l;
                rightCnt = r;
            }
            return 1 + l + r;
        };

        countNodes(countNodes, root);
        int parentCnt = n - 1 - leftCnt - rightCnt;
        int best = max({leftCnt, rightCnt, parentCnt});
        return best > n / 2;
    }
};