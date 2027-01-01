class Solution {
    static vector<bool> sieve(int mx) {
        vector<bool> p(mx + 1, true);
        if (mx >= 0) p[0] = false;
        if (mx >= 1) p[1] = false;
        for (int i = 2; i * i <= mx; ++i) {
            if (p[i]) {
                for (int j = i * i; j <= mx; j += i) p[j] = false;
            }
        }
        return p;
    }

public:
    int primeSubarray(vector<int>& nums, int k) {
        int mx = *max_element(nums.begin(), nums.end());
        auto isPrime = sieve(mx);

        deque<int> minDq, maxDq; // indices of primes
        vector<int> primeIdx;
        int l = 0;
        long long ans = 0;

        for (int r = 0; r < (int)nums.size(); ++r) {
            if (isPrime[nums[r]]) {
                primeIdx.push_back(r);
                while (!minDq.empty() && nums[minDq.back()] >= nums[r]) minDq.pop_back();
                minDq.push_back(r);
                while (!maxDq.empty() && nums[maxDq.back()] <= nums[r]) maxDq.pop_back();
                maxDq.push_back(r);

                while (!minDq.empty() && !maxDq.empty() &&
                       nums[maxDq.front()] - nums[minDq.front()] > k) {
                    if (minDq.front() == l) minDq.pop_front();
                    if (maxDq.front() == l) maxDq.pop_front();
                    ++l;
                }
            }

            if (primeIdx.size() >= 2) {
                int secondLastPrime = primeIdx[primeIdx.size() - 2];
                int limit = min(secondLastPrime, r);
                if (limit >= l) ans += (limit - l + 1);
            }
        }
        return static_cast<int>(ans);
    }
};