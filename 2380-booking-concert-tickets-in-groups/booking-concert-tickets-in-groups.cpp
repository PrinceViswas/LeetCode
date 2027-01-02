class BookMyShow {
private:
    int n;
    long long m;
    vector<long long> rem;
    vector<long long> maxTree;
    vector<long long> sumTree;
    int firstNonEmpty = 0;

    void build(int node, int l, int r) {
        if (l == r) {
            maxTree[node] = sumTree[node] = m;
            return;
        }
        int mid = l + (r - l) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
        maxTree[node] = max(maxTree[node * 2], maxTree[node * 2 + 1]);
        sumTree[node] = sumTree[node * 2] + sumTree[node * 2 + 1];
    }

    int findFirstRow(int node, int l, int r, int ql, int qr, long long k) {
        if (l > qr || r < ql || maxTree[node] < k) return -1;
        if (l == r) return l;
        int mid = l + (r - l) / 2;
        int res = findFirstRow(node * 2, l, mid, ql, qr, k);
        if (res != -1) return res;
        return findFirstRow(node * 2 + 1, mid + 1, r, ql, qr, k);
    }

    long long querySum(int node, int l, int r, int ql, int qr) {
        if (l > qr || r < ql) return 0;
        if (ql <= l && r <= qr) return sumTree[node];
        int mid = l + (r - l) / 2;
        return querySum(node * 2, l, mid, ql, qr) +
               querySum(node * 2 + 1, mid + 1, r, ql, qr);
    }

    void updateRow(int node, int l, int r, int idx, long long val) {
        if (l == r) {
            rem[idx] = maxTree[node] = sumTree[node] = val;
            return;
        }
        int mid = l + (r - l) / 2;
        if (idx <= mid) updateRow(node * 2, l, mid, idx, val);
        else updateRow(node * 2 + 1, mid + 1, r, idx, val);
        maxTree[node] = max(maxTree[node * 2], maxTree[node * 2 + 1]);
        sumTree[node] = sumTree[node * 2] + sumTree[node * 2 + 1];
    }

public:
    BookMyShow(int n, int m) : n(n), m(m), rem(n, m), maxTree(4 * n), sumTree(4 * n) {
        build(1, 0, n - 1);
    }

    vector<int> gather(int k, int maxRow) {
        if (k > m) return {};
        int row = findFirstRow(1, 0, n - 1, 0, maxRow, k);
        if (row == -1) return {};
        int seat = static_cast<int>(m - rem[row]);
        updateRow(1, 0, n - 1, row, rem[row] - k);
        return {row, seat};
    }

    bool scatter(int k, int maxRow) {
        long long total = querySum(1, 0, n - 1, 0, maxRow);
        if (total < k) return false;

        long long need = k;
        int row = max(firstNonEmpty, 0);
        while (row <= maxRow && need > 0) {
            long long take = min(rem[row], need);
            if (take > 0) {
                need -= take;
                updateRow(1, 0, n - 1, row, rem[row] - take);
            }
            if (rem[row] == 0 && row == firstNonEmpty) {
                ++firstNonEmpty;
            }
            ++row;
        }
        return true;
    }
};