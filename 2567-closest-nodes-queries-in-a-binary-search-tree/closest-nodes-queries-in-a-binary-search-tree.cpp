class Solution {
    void inorder(TreeNode* node, vector<int>& vals) {
        if (!node) return;
        inorder(node->left, vals);
        vals.push_back(node->val);
        inorder(node->right, vals);
    }
public:
    vector<vector<int>> closestNodes(TreeNode* root, vector<int>& queries) {
        vector<int> vals;
        inorder(root, vals);

        vector<vector<int>> ans;
        ans.reserve(queries.size());
        for (int q : queries) {
            auto hiIt = lower_bound(vals.begin(), vals.end(), q);
            int maxVal = (hiIt == vals.end()) ? -1 : *hiIt;

            auto loIt = upper_bound(vals.begin(), vals.end(), q);
            int minVal = (loIt == vals.begin()) ? -1 : *prev(loIt);

            ans.push_back({minVal, maxVal});
        }
        return ans;
    }
};