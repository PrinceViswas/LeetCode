class Solution {
public:
    TreeNode* canMerge(vector<TreeNode*>& trees) {
        int n = static_cast<int>(trees.size());
        unordered_map<int, TreeNode*> roots;
        unordered_set<int> leaves;

        for (TreeNode* t : trees) {
            roots[t->val] = t;
            if (t->left) leaves.insert(t->left->val);
            if (t->right) leaves.insert(t->right->val);
        }

        TreeNode* candidate = nullptr;
        for (TreeNode* t : trees) {
            if (!leaves.count(t->val)) {
                if (candidate != nullptr) return nullptr;
                candidate = t;
            }
        }
        if (!candidate) return nullptr;

        int mergedCount = 0;
        unordered_set<TreeNode*> used;

        auto mergeDfs = [&](auto& self, TreeNode* node) -> void {
            if (!node) return;
            if (!node->left && !node->right) {
                auto it = roots.find(node->val);
                if (it != roots.end() && it->second != candidate && !used.count(it->second)) {
                    TreeNode* sub = it->second;
                    used.insert(sub);
                    node->left = sub->left;
                    node->right = sub->right;
                    ++mergedCount;
                }
            }
            self(self, node->left);
            self(self, node->right);
        };

        used.insert(candidate);
        mergeDfs(mergeDfs, candidate);

        if (static_cast<int>(used.size()) != n || mergedCount != n - 1) {
            return nullptr;
        }

        auto isValidBST = [&](auto& self, TreeNode* node, long long lo, long long hi) -> bool {
            if (!node) return true;
            if (node->val <= lo || node->val >= hi) return false;
            return self(self, node->left, lo, node->val) &&
                   self(self, node->right, node->val, hi);
        };

        return isValidBST(isValidBST, candidate, LLONG_MIN, LLONG_MAX) ? candidate : nullptr;
    }
};