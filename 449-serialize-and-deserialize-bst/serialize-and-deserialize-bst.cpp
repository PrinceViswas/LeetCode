class Codec {
public:
    string serialize(TreeNode* root) {
        string out;
        function<void(TreeNode*)> dfs = [&](TreeNode* node) {
            if (!node) return;
            if (!out.empty()) out.push_back(',');
            out += to_string(node->val);
            dfs(node->left);
            dfs(node->right);
        };
        dfs(root);
        return out;
    }

    TreeNode* deserialize(string data) {
        if (data.empty()) return nullptr;
        vector<int> vals;
        int cur = 0, sign = 1;
        bool hasDigit = false;
        for (size_t i = 0; i <= data.size(); ++i) {
            char c = (i < data.size()) ? data[i] : ',';
            if (c == '-') {
                sign = -1;
            } else if (c >= '0' && c <= '9') {
                cur = cur * 10 + (c - '0');
                hasDigit = true;
            } else if (c == ',' && hasDigit) {
                vals.push_back(sign * cur);
                cur = 0;
                sign = 1;
                hasDigit = false;
            }
        }
        int idx = 0;
        function<TreeNode*(long long, long long)> build = [&](long long lo, long long hi) -> TreeNode* {
            if (idx >= (int)vals.size()) return nullptr;
            int v = vals[idx];
            if (v < lo || v > hi) return nullptr;
            ++idx;
            TreeNode* node = new TreeNode(v);
            node->left = build(lo, v);
            node->right = build(v, hi);
            return node;
        };
        return build(LLONG_MIN, LLONG_MAX);
    }
};