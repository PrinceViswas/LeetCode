class Solution {
private:
    static constexpr long long MOD = 1000000007LL;

    struct Node {
        long long f00 = 0;
        long long f01 = 0;
        long long f10 = 0;
        long long f11 = 0;
    };

    static Node makeLeaf(long long val) {
        long long pick = max(0LL, val);
        return Node{0LL, 0LL, 0LL, pick};
    }

    static Node mergeNodes(const Node& L, const Node& R) {
        Node res;
        res.f00 = max({L.f00 + R.f00, L.f00 + R.f10, L.f01 + R.f00});
        res.f01 = max({L.f00 + R.f01, L.f00 + R.f11, L.f01 + R.f01});
        res.f10 = max({L.f10 + R.f00, L.f10 + R.f10, L.f11 + R.f00});
        res.f11 = max({L.f10 + R.f01, L.f10 + R.f11, L.f11 + R.f01});
        return res;
    }

    vector<Node> tree;
    int n;

    void build(const vector<int>& nums, int idx, int l, int r) {
        if (l == r) {
            tree[idx] = makeLeaf(nums[l]);
            return;
        }
        int mid = l + (r - l) / 2;
        build(nums, idx * 2, l, mid);
        build(nums, idx * 2 + 1, mid + 1, r);
        tree[idx] = mergeNodes(tree[idx * 2], tree[idx * 2 + 1]);
    }

    void update(int idx, int l, int r, int pos, long long val) {
        if (l == r) {
            tree[idx] = makeLeaf(val);
            return;
        }
        int mid = l + (r - l) / 2;
        if (pos <= mid) {
            update(idx * 2, l, mid, pos, val);
        } else {
            update(idx * 2 + 1, mid + 1, r, pos, val);
        }
        tree[idx] = mergeNodes(tree[idx * 2], tree[idx * 2 + 1]);
    }

public:
    int maximumSumSubsequence(vector<int>& nums, vector<vector<int>>& queries) {
        n = static_cast<int>(nums.size());
        tree.resize(4 * n);
        build(nums, 1, 0, n - 1);

        long long total = 0;
        for (const auto& q : queries) {
            int pos = q[0];
            long long val = q[1];
            update(1, 0, n - 1, pos, val);
            total = (total + tree[1].f11) % MOD;
        }
        return static_cast<int>(total);
    }
};