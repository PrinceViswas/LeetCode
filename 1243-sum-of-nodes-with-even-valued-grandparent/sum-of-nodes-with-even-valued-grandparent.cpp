class Solution {
    void dfs(TreeNode* node, bool parentEven, bool grandEven, int& sum) {
        if (!node) return;
        if (grandEven) sum += node->val;
        bool curEven = (node->val % 2 == 0);
        dfs(node->left, curEven, parentEven, sum);
        dfs(node->right, curEven, parentEven, sum);
    }
public:
    int sumEvenGrandparent(TreeNode* root) {
        int sum = 0;
        dfs(root, false, false, sum);
        return sum;
    }
};