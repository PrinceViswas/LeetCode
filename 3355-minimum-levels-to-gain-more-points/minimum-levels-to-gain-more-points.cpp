class Solution {
public:
    int minimumLevels(vector<int>& possible) {
        int n = static_cast<int>(possible.size());
        long long total = 0;
        for (int x : possible) total += (x == 1 ? 1 : -1);

        long long alice = 0;
        for (int i = 0; i < n - 1; ++i) {
            alice += (possible[i] == 1 ? 1 : -1);
            if (alice > total - alice) return i + 1;
        }
        return -1;
    }
};