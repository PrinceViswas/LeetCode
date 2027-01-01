class Solution {
public:
    vector<int> findMode(TreeNode* root) {
        vector<int> modes;
        long long prevVal = LLONG_MIN;
        int streak = 0, maxStreak = 0;
        function<void(TreeNode*)> inorder = [&](TreeNode* node) {
            if (!node) return;
            inorder(node->left);
            if (node->val == prevVal) {
                ++streak;
            } else {
                prevVal = node->val;
                streak = 1;
            }
            if (streak > maxStreak) {
                maxStreak = streak;
                modes = {node->val};
            } else if (streak == maxStreak) {
                modes.push_back(node->val);
            }
            inorder(node->right);
        };
        inorder(root);
        return modes;
    }
};