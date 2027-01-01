class Solution {
public:
    int findSecondMinimumValue(TreeNode* root) {
        if (!root) return -1;
        int rootVal = root->val;
        function<long long(TreeNode*)> dfs = [&](TreeNode* node) -> long long {
            if (!node) return LLONG_MAX;
            if (node->val > rootVal) return node->val;
            long long l = dfs(node->left);
            long long r = dfs(node->right);
            return min(l, r);
        };
        long long ans = dfs(root);
        return ans == LLONG_MAX ? -1 : (int)ans;
    }
};