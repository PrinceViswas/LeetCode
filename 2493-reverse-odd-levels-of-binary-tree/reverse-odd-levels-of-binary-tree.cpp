class Solution {
public:
    TreeNode* reverseOddLevels(TreeNode* root) {
        if (!root) return nullptr;
        queue<TreeNode*> q;
        q.push(root);
        int level = 0;

        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            vector<TreeNode*> row;
            row.reserve(sz);
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();
                row.push_back(node);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            if (level % 2 == 1) {
                int l = 0, r = sz - 1;
                while (l < r) {
                    swap(row[l]->val, row[r]->val);
                    ++l;
                    --r;
                }
            }
            ++level;
        }
        return root;
    }
};