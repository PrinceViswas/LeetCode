class Solution {
public:
    TreeNode* recoverFromPreorder(string traversal) {
        vector<TreeNode*> st;
        int i = 0, n = static_cast<int>(traversal.size());
        while (i < n) {
            int depth = 0;
            while (i < n && traversal[i] == '-') {
                ++depth;
                ++i;
            }
            int val = 0;
            while (i < n && isdigit(static_cast<unsigned char>(traversal[i]))) {
                val = val * 10 + (traversal[i] - '0');
                ++i;
            }
            TreeNode* node = new TreeNode(val);
            while (static_cast<int>(st.size()) > depth) st.pop_back();
            if (!st.empty()) {
                if (!st.back()->left) st.back()->left = node;
                else st.back()->right = node;
            }
            st.push_back(node);
        }
        return st.empty() ? nullptr : st.front();
    }
};