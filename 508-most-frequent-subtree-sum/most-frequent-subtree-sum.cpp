class Solution {
public:
    vector<int> findFrequentTreeSum(TreeNode* root) {
        unordered_map<int, int> freq;
        int maxFreq = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
            if (!node) return 0;
            int sum = node->val + dfs(node->left) + dfs(node->right);
            int c = ++freq[sum];
            if (c > maxFreq) maxFreq = c;
            return sum;
        };
        dfs(root);
        vector<int> ans;
        for (const auto& [sum, c] : freq) {
            if (c == maxFreq) ans.push_back(sum);
        }
        return ans;
    }
};