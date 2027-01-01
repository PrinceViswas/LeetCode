class Solution {
public:
    bool primeSubOperation(vector<int>& nums) {
        int maxVal = *max_element(nums.begin(), nums.end());
        vector<bool> isPrime(maxVal + 1, true);
        isPrime[0] = isPrime[1] = false;
        for (int i = 2; i * i <= maxVal; ++i) {
            if (isPrime[i]) {
                for (int j = i * i; j <= maxVal; j += i) isPrime[j] = false;
            }
        }
        vector<int> primes;
        for (int i = 2; i <= maxVal; ++i) {
            if (isPrime[i]) primes.push_back(i);
        }

        int prev = 0;
        for (int x : nums) {
            int limit = x - prev;
            auto it = lower_bound(primes.begin(), primes.end(), limit);
            if (it != primes.begin()) {
                x -= *(--it);
            }
            if (x <= prev) return false;
            prev = x;
        }
        return true;
    }
};