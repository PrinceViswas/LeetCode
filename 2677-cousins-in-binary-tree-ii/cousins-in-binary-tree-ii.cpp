class Solution {
public:
    TreeNode* replaceValueInTree(TreeNode* root) {
        if (!root) return nullptr;

        vector<long long> levelSum;
        queue<TreeNode*> q;
        q.push(root);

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
            levelSum.push_back(sum);
        }

        root->val = 0;
        q.push(root);
        int depth = 0;

        while (!q.empty()) {
            int sz = static_cast<int>(q.size());
            long long nextLevelSum = (depth + 1 < static_cast<int>(levelSum.size()))
                                         ? levelSum[depth + 1]
                                         : 0;
            for (int i = 0; i < sz; ++i) {
                TreeNode* node = q.front();
                q.pop();

                long long siblingSum = 0;
                if (node->left) siblingSum += node->left->val;
                if (node->right) siblingSum += node->right->val;

                long long cousinSum = nextLevelSum - siblingSum;
                if (node->left) {
                    node->left->val = static_cast<int>(cousinSum);
                    q.push(node->left);
                }
                if (node->right) {
                    node->right->val = static_cast<int>(cousinSum);
                    q.push(node->right);
                }
            }
            ++depth;
        }

        return root;
    }
};