class Solution {
public:
    vector<TreeNode*> generateTrees(int n) {
        function<vector<TreeNode*>(int, int)> build = [&](int lo, int hi) {
            if (lo > hi) return vector<TreeNode*>{nullptr};
            vector<TreeNode*> res;
            for (int i = lo; i <= hi; ++i) {
                auto lefts = build(lo, i - 1);
                auto rights = build(i + 1, hi);
                for (auto l : lefts) {
                    for (auto r : rights) {
                        res.push_back(new TreeNode(i, l, r));
                    }
                }
            }
            return res;
        };
        return build(1, n);
    }
};