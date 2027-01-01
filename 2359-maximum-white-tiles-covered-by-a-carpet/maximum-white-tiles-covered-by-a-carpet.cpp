class Solution {
public:
    int maximumWhiteTiles(vector<vector<int>>& tiles, int carpetLen) {
        sort(tiles.begin(), tiles.end(), [](const auto& a, const auto& b) {
            return a[0] < b[0];
        });
        int n = static_cast<int>(tiles.size());
        vector<long long> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + (tiles[i][1] - tiles[i][0] + 1LL);
        }

        long long ans = 0;
        int right = 0;
        for (int left = 0; left < n; ++left) {
            long long endPos = static_cast<long long>(tiles[left][0]) + carpetLen - 1;
            while (right < n && tiles[right][1] <= endPos) {
                ++right;
            }
            long long covered = pref[right] - pref[left];
            if (right < n && tiles[right][0] <= endPos) {
                covered += endPos - tiles[right][0] + 1;
            }
            ans = max(ans, covered);
        }
        return static_cast<int>(ans);
    }
};