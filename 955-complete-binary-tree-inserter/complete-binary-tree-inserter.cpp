class CBTInserter {
    vector<TreeNode*> nodes;
public:
    CBTInserter(TreeNode* root) {
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();
            nodes.push_back(cur);
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
    }

    int insert(int val) {
        int idx = static_cast<int>(nodes.size());
        TreeNode* parent = nodes[(idx - 1) / 2];
        TreeNode* child = new TreeNode(val);
        if (!parent->left) parent->left = child;
        else parent->right = child;
        nodes.push_back(child);
        return parent->val;
    }

    TreeNode* get_root() {
        return nodes.empty() ? nullptr : nodes[0];
    }
};