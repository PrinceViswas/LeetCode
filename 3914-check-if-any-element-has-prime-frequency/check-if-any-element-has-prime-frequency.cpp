class Solution {
    bool isPrime(int x) {
        if (x < 2) return false;
        for (int d = 2; d * d <= x; ++d) {
            if (x % d == 0) return false;
        }
        return true;
    }

public:
    bool checkPrimeFrequency(vector<int>& nums) {
        unordered_map<int, int> freq;
        for (int x : nums) ++freq[x];
        for (auto& [_, c] : freq) {
            if (isPrime(c)) return true;
        }
        return false;
    }
};