class Solution {
    static constexpr long long MOD = 1'000'000'007;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int maximumScore(vector<int>& nums, int k) {
        int n = nums.size();
        int mx = *max_element(nums.begin(), nums.end());

        vector<int> spf(mx + 1, 0);
        for (int i = 2; i <= mx; ++i) {
            if (spf[i] == 0) {
                for (int j = i; j <= mx; j += i) {
                    if (spf[j] == 0) spf[j] = i;
                }
            }
        }

        vector<int> score(n, 0);
        for (int i = 0; i < n; ++i) {
            int x = nums[i];
            while (x > 1) {
                int p = spf[x];
                ++score[i];
                while (x % p == 0) x /= p;
            }
        }

        vector<long long> left(n), right(n);
        stack<int> st;
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && score[st.top()] < score[i]) st.pop();
            left[i] = st.empty() ? (i + 1) : (i - st.top());
            st.push(i);
        }
        while (!st.empty()) st.pop();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && score[st.top()] <= score[i]) st.pop();
            right[i] = st.empty() ? (n - i) : (st.top() - i);
            st.push(i);
        }

        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return nums[a] > nums[b];
        });

        long long ans = 1, rem = k;
        for (int idx : order) {
            if (rem == 0) break;
            long long cnt = min(rem, left[idx] * right[idx]);
            ans = (ans * modPow(nums[idx], cnt)) % MOD;
            rem -= cnt;
        }
        return (int)ans;
    }
};