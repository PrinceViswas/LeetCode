class Solution {
    bool isPrime(long long x) {
        if (x < 2) return false;
        if (x % 2 == 0) return x == 2;
        for (long long d = 3; d * d <= x; d += 2) {
            if (x % d == 0) return false;
        }
        return true;
    }

public:
    long long sumOfLargestPrimes(string s) {
        int n = s.size();
        set<long long> primes;
        for (int i = 0; i < n; ++i) {
            long long val = 0;
            for (int j = i; j < n; ++j) {
                val = val * 10 + (s[j] - '0');
                if (isPrime(val)) primes.insert(val);
            }
        }
        long long sum = 0;
        int take = 0;
        for (auto it = primes.rbegin(); it != primes.rend() && take < 3; ++it, ++take) {
            sum += *it;
        }
        return sum;
    }
};