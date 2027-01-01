class Solution {
    static constexpr long long MOD = 1e9 + 7;
    long long totalSum = 0;
    long long bestProd = 0;

    long long sumTree(TreeNode* node) {
        if (!node) return 0;
        return node->val + sumTree(node->left) + sumTree(node->right);
    }

    long long dfs(TreeNode* node) {
        if (!node) return 0;
        long long s = node->val + dfs(node->left) + dfs(node->right);
        bestProd = max(bestProd, s * (totalSum - s));
        return s;
    }
public:
    int maxProduct(TreeNode* root) {
        totalSum = sumTree(root);
        dfs(root);
        return static_cast<int>(bestProd % MOD);
    }
};