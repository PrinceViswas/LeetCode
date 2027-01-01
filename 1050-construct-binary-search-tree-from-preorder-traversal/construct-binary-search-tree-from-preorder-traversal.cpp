class Solution {
public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        int idx = 0;
        auto build = [&](auto& self, int bound) -> TreeNode* {
            if (idx >= static_cast<int>(preorder.size()) || preorder[idx] > bound) {
                return nullptr;
            }
            TreeNode* node = new TreeNode(preorder[idx++]);
            node->left = self(self, node->val);
            node->right = self(self, bound);
            return node;
        };
        return build(build, INT_MAX);
    }
};