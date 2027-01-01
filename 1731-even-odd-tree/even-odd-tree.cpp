class Solution {
public:
    bool isEvenOddTree(TreeNode* root) {
        if (!root) return true;
        queue<TreeNode*> q;
        q.push(root);
        int level = 0;

        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            bool evenLevel = (level % 2 == 0);
            int prev = evenLevel ? INT_MIN : INT_MAX;

            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                int val = node->val;

                if (evenLevel) {
                    if (val % 2 == 0 || val <= prev) return false;
                } else {
                    if (val % 2 != 0 || val >= prev) return false;
                }
                prev = val;

                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            ++level;
        }
        return true;
    }
};