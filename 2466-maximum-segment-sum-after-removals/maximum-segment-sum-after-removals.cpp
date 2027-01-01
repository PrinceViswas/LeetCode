class Solution {
    struct DSU {
        vector<int> parent;
        vector<long long> sum;
        vector<bool> active;
        explicit DSU(int n) : parent(n), sum(n, 0), active(n, false) {
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a == b) return;
            parent[b] = a;
            sum[a] += sum[b];
        }
    };

public:
    vector<long long> maximumSegmentSum(vector<int>& nums, vector<int>& removeQueries) {
        int n = static_cast<int>(nums.size());
        DSU dsu(n);
        vector<long long> ans(n, 0);
        long long best = 0;

        for (int q = n - 1; q >= 0; --q) {
            ans[q] = best;
            int idx = removeQueries[q];
            dsu.active[idx] = true;
            dsu.sum[idx] = nums[idx];

            if (idx > 0 && dsu.active[idx - 1]) dsu.unite(idx, idx - 1);
            if (idx + 1 < n && dsu.active[idx + 1]) dsu.unite(idx, idx + 1);

            best = max(best, dsu.sum[dsu.find(idx)]);
        }
        return ans;
    }
};