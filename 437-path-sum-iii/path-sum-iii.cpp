class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        unordered_map<long long, int> prefix;
        prefix[0] = 1;
        long long target = targetSum;
        function<int(TreeNode*, long long)> dfs = [&](TreeNode* node, long long cur) -> int {
            if (!node) return 0;
            cur += node->val;
            int count = 0;
            auto it = prefix.find(cur - target);
            if (it != prefix.end()) count += it->second;
            ++prefix[cur];
            count += dfs(node->left, cur);
            count += dfs(node->right, cur);
            --prefix[cur];
            return count;
        };
        return dfs(root, 0);
    }
};