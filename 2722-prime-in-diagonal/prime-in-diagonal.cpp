class Solution {
    bool isPrime(int x) {
        if (x < 2) return false;
        for (int i = 2; i * i <= x; ++i) {
            if (x % i == 0) return false;
        }
        return true;
    }
public:
    int diagonalPrime(vector<vector<int>>& nums) {
        int n = nums.size(), best = 0;
        for (int i = 0; i < n; ++i) {
            int a = nums[i][i], b = nums[i][n - 1 - i];
            if (a > best && isPrime(a)) best = a;
            if (b > best && isPrime(b)) best = b;
        }
        return best;
    }
};