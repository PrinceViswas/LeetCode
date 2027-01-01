class Solution {
public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        unordered_map<string, int> seen;
        vector<TreeNode*> ans;
        function<string(TreeNode*)> dfs = [&](TreeNode* node) -> string {
            if (!node) return "#";
            string key = to_string(node->val) + "," + dfs(node->left) + "," + dfs(node->right);
            if (++seen[key] == 2) ans.push_back(node);
            return key;
        };
        dfs(root);
        return ans;
    }
};