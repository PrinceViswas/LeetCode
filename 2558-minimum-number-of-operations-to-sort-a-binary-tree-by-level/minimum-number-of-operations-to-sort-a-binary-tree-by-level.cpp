class Solution {
    int minSwapsToSort(const vector<int>& vals) {
        int n = static_cast<int>(vals.size());
        vector<pair<int, int>> indexed(n);
        for (int i = 0; i < n; ++i) {
            indexed[i] = {vals[i], i};
        }
        sort(indexed.begin(), indexed.end());

        vector<bool> vis(n, false);
        int swaps = 0;
        for (int i = 0; i < n; ++i) {
            if (vis[i] || indexed[i].second == i) continue;
            int cycleLen = 0;
            int cur = i;
            while (!vis[cur]) {
                vis[cur] = true;
                cur = indexed[cur].second;
                ++cycleLen;
            }
            if (cycleLen > 1) swaps += cycleLen - 1;
        }
        return swaps;
    }

public:
    int minimumOperations(TreeNode* root) {
        if (!root) return 0;
        queue<TreeNode*> q;
        q.push(root);
        int ops = 0;

        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            vector<int> vals;
            vals.reserve(sz);
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                vals.push_back(node->val);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            ops += minSwapsToSort(vals);
        }
        return ops;
    }
};