class DSU {
    vector<int> parent, sz;
public:
    DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
    }
};

class Solution {
public:
    vector<bool> areConnected(int n, int threshold, vector<vector<int>>& queries) {
        DSU dsu(n);
        for (int g = threshold + 1; g <= n; ++g) {
            for (int m = g * 2; m <= n; m += g) {
                dsu.unite(g, m);
            }
        }
        vector<bool> ans;
        ans.reserve(queries.size());
        for (auto& q : queries) {
            ans.push_back(dsu.find(q[0]) == dsu.find(q[1]));
        }
        return ans;
    }
};