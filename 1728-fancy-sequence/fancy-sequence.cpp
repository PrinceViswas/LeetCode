class Fancy {
    static constexpr long long MOD = 1'000'000'007;
    vector<long long> vals;
    long long a = 1, b = 0;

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
    Fancy() {}
    void append(int val) {
        long long x = (val - b + MOD) % MOD;
        vals.push_back((x * modPow(a, MOD - 2)) % MOD);
    }
    void addAll(int inc) {
        b = (b + inc) % MOD;
    }
    void multAll(int m) {
        a = (a * m) % MOD;
        b = (b * m) % MOD;
    }
    int getIndex(int idx) {
        if (idx >= (int)vals.size()) return -1;
        return (a * vals[idx] + b) % MOD;
    }
};