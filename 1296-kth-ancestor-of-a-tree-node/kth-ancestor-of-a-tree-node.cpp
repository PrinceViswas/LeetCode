class TreeAncestor {
private:
    static constexpr int MAX_LOG = 16;
    vector<vector<int>> up; // up[j][node] = 2^j-th ancestor of node, or -1

public:
    TreeAncestor(int n, vector<int>& parent) : up(MAX_LOG, vector<int>(n, -1)) {
        for (int i = 0; i < n; ++i) {
            up[0][i] = parent[i];
        }
        for (int j = 1; j < MAX_LOG; ++j) {
            for (int i = 0; i < n; ++i) {
                int prev = up[j - 1][i];
                if (prev != -1) {
                    up[j][i] = up[j - 1][prev];
                }
            }
        }
    }

    int getKthAncestor(int node, int k) {
        for (int j = 0; j < MAX_LOG && node != -1; ++j) {
            if ((k >> j) & 1) {
                node = up[j][node];
            }
        }
        return node;
    }
};