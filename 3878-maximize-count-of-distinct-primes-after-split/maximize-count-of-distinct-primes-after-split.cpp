class Solution {
    struct SegTree {
        int n;
        vector<int> mx, lazy;
        SegTree(int n) : n(n), mx(4 * n, 0), lazy(4 * n, 0) {}

        void push(int node) {
            if (lazy[node]) {
                for (int c : {node * 2, node * 2 + 1}) {
                    mx[c] += lazy[node];
                    lazy[c] += lazy[node];
                }
                lazy[node] = 0;
            }
        }

        void add(int node, int l, int r, int ql, int qr, int val) {
            if (ql > qr) return;
            if (ql <= l && r <= qr) {
                mx[node] += val;
                lazy[node] += val;
                return;
            }
            push(node);
            int mid = (l + r) / 2;
            if (ql <= mid) add(node * 2, l, mid, ql, qr, val);
            if (qr > mid) add(node * 2 + 1, mid + 1, r, ql, qr, val);
            mx[node] = max(mx[node * 2], mx[node * 2 + 1]);
        }
    };

    static bool isPrime(int x) {
        if (x < 2) return false;
        for (int d = 2; d * d <= x; ++d) {
            if (x % d == 0) return false;
        }
        return true;
    }

public:
    vector<int> maximumCount(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        unordered_map<int, set<int>> pos;
        for (int i = 0; i < n; ++i) {
            if (isPrime(nums[i])) pos[nums[i]].insert(i);
        }

        SegTree st(max(1, n - 1));
        auto applyPrime = [&](int p, int sign) {
            auto it = pos.find(p);
            if (it == pos.end() || it->second.empty()) return;
            int firstIdx = *it->second.begin();
            int lastIdx = *it->second.rbegin();
            // Contribution to left half (split > firstIdx)
            if (firstIdx + 1 <= n - 1) st.add(1, 0, n - 2, firstIdx, n - 2, sign);
            // Contribution to right half (split <= lastIdx)
            if (lastIdx >= 1) st.add(1, 0, n - 2, 0, min(lastIdx - 1, n - 2), sign);
        };

        for (auto& [p, _] : pos) applyPrime(p, +1);

        vector<int> ans;
        ans.reserve(queries.size());
        for (auto& q : queries) {
            int idx = q[0], val = q[1];
            int oldVal = nums[idx];
            if (oldVal != val) {
                if (isPrime(oldVal)) {
                    applyPrime(oldVal, -1);
                    pos[oldVal].erase(idx);
                    if (pos[oldVal].empty()) pos.erase(oldVal);
                    else applyPrime(oldVal, +1);
                }
                nums[idx] = val;
                if (isPrime(val)) {
                    applyPrime(val, -1);
                    pos[val].insert(idx);
                    applyPrime(val, +1);
                }
            }
            ans.push_back(n <= 1 ? 0 : st.mx[1]);
        }
        return ans;
    }
};