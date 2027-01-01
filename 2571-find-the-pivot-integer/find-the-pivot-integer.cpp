class Solution {
public:
    int pivotInteger(int n) {
        long long total = static_cast<long long>(n) * (n + 1) / 2;
        long long x = static_cast<long long>(sqrt(static_cast<long double>(total)));
        return (x * x == total) ? static_cast<int>(x) : -1;
    }
};