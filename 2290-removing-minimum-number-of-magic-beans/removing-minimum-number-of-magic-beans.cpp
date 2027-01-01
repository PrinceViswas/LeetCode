class Solution {
public:
    long long minimumRemoval(vector<int>& beans) {
        sort(beans.begin(), beans.end());
        int n = static_cast<int>(beans.size());
        long long total = 0;
        for (int b : beans) total += b;

        long long bestKept = 0;
        for (int i = 0; i < n; ++i) {
            long long kept = static_cast<long long>(beans[i]) * (n - i);
            bestKept = max(bestKept, kept);
        }
        return total - bestKept;
    }
};