class Solution {
public:
    long long kthLargestLevelSum(TreeNode* root, int k) {
        if (!root) return -1;

        queue<TreeNode*> q;
        q.push(root);
        vector<long long> levelSums;

        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            long long sum = 0;
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                sum += node->val;
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            levelSums.push_back(sum);
        }

        if (static_cast<int>(levelSums.size()) < k) {
            return -1;
        }

        sort(levelSums.begin(), levelSums.end(), greater<long long>());
        return levelSums[k - 1];
    }
};