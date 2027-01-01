class Solution {
public:
    int widthOfBinaryTree(TreeNode* root) {
        if (!root) return 0;
        queue<pair<TreeNode*, unsigned long long>> q;
        q.push({root, 0});
        unsigned long long best = 0;
        while (!q.empty()) {
            int sz = q.size();
            unsigned long long base = q.front().second;
            unsigned long long first = 0, last = 0;
            for (int i = 0; i < sz; ++i) {
                auto [node, idx] = q.front();
                q.pop();
                unsigned long long norm = idx - base;
                if (i == 0) first = norm;
                if (i == sz - 1) last = norm;
                if (node->left) q.push({node->left, norm * 2});
                if (node->right) q.push({node->right, norm * 2 + 1});
            }
            best = max(best, last - first + 1);
        }
        return (int)best;
    }
};