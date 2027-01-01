class Solution {
public:
    int nonSpecialCount(int l, int r) {
        int lim = static_cast<int>(sqrt(r));
        vector<bool> isPrime(lim + 1, true);
        if (lim >= 0) isPrime[0] = false;
        if (lim >= 1) isPrime[1] = false;
        for (int i = 2; i * i <= lim; ++i) {
            if (isPrime[i]) {
                for (int j = i * i; j <= lim; j += i) isPrime[j] = false;
            }
        }
        int special = 0;
        for (int p = 2; p <= lim; ++p) {
            if (isPrime[p]) {
                long long sq = 1LL * p * p;
                if (sq >= l && sq <= r) ++special;
            }
        }
        return (r - l + 1) - special;
    }
};