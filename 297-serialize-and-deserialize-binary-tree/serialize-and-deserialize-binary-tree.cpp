class Codec {
public:
    string serialize(TreeNode* root) {
        string out;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (!node) {
                out += "#,";
                return;
            }
            out += to_string(node->val) + ",";
            dfs(node->left);
            dfs(node->right);
        };
        dfs(root);
        return out;
    }

    TreeNode* deserialize(string data) {
        vector<string> tokens;
        string cur;
        for (char c : data) {
            if (c == ',') {
                tokens.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(c);
            }
        }
        int idx = 0;
        function<TreeNode*()> build = [&]() -> TreeNode* {
            if (idx >= (int)tokens.size() || tokens[idx] == "#") {
                ++idx;
                return nullptr;
            }
            TreeNode* node = new TreeNode(stoi(tokens[idx++]));
            node->left = build();
            node->right = build();
            return node;
        };
        return build();
    }
};