class Solution {
    struct Info {
        bool ok;
        long long lo;
        long long hi;
        long long sum;
    };
    long long best = 0;

    Info dfs(TreeNode* node) {
        if (!node) return {true, LLONG_MAX, LLONG_MIN, 0};
        Info l = dfs(node->left);
        Info r = dfs(node->right);
        if (l.ok && r.ok && node->val > l.hi && node->val < r.lo) {
            long long s = l.sum + r.sum + node->val;
            best = max(best, s);
            return {true, min(l.lo, (long long)node->val), max(r.hi, (long long)node->val), s};
        }
        return {false, 0, 0, 0};
    }
public:
    int maxSumBST(TreeNode* root) {
        dfs(root);
        return static_cast<int>(best);
    }
};