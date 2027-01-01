class Solution {
public:
    vector<bool> canMakePalindromeQueries(string s, vector<vector<int>>& queries) {
        int n = static_cast<int>(s.size());
        int m = n / 2;

        string L = s.substr(0, m);
        string R(m, ' ');
        for (int i = 0; i < m; ++i) {
            R[i] = s[n - 1 - i];
        }

        vector<array<int, 26>> prefL(m + 1), prefR(m + 1);
        prefL[0].fill(0);
        prefR[0].fill(0);
        vector<int> diffPref(m + 1, 0);

        for (int i = 0; i < m; ++i) {
            prefL[i + 1] = prefL[i];
            prefR[i + 1] = prefR[i];
            ++prefL[i + 1][L[i] - 'a'];
            ++prefR[i + 1][R[i] - 'a'];
            diffPref[i + 1] = diffPref[i] + (L[i] != R[i] ? 1 : 0);
        }

        auto getFreq = [](const vector<array<int, 26>>& pref, int l, int r) {
            array<int, 26> cnt{};
            if (l > r) return cnt;
            for (int c = 0; c < 26; ++c) {
                cnt[c] = pref[r + 1][c] - pref[l][c];
            }
            return cnt;
        };

        auto hasDiff = [&](int l, int r) -> bool {
            if (l > r) return false;
            return (diffPref[r + 1] - diffPref[l]) > 0;
        };

        auto checkSide = [&](array<int, 26> avail,
                             const array<int, 26>& oppTotal,
                             const array<int, 26>& oppEditable) -> bool {
            for (int c = 0; c < 26; ++c) {
                int needed = oppTotal[c] - oppEditable[c];
                if (needed < 0 || avail[c] < needed) return false;
                avail[c] -= needed;
            }
            return true;
        };

        vector<bool> ans;
        ans.reserve(queries.size());

        for (const auto& q : queries) {
            int l1 = q[0], r1 = q[1];
            int l2 = n - 1 - q[3], r2 = n - 1 - q[2];

            // Check fixed regions outside both [l1, r1] and [l2, r2].
            int minL = min(l1, l2);
            int maxR = max(r1, r2);
            if (hasDiff(0, minL - 1) || hasDiff(maxR + 1, m - 1)) {
                ans.push_back(false);
                continue;
            }

            if (r1 < l2) {
                // [l1, r1] and [l2, r2] are strictly disjoint.
                if (hasDiff(r1 + 1, l2 - 1)) {
                    ans.push_back(false);
                    continue;
                }
                auto fL1 = getFreq(prefL, l1, r1);
                auto fR1 = getFreq(prefR, l1, r1);
                auto fL2 = getFreq(prefL, l2, r2);
                auto fR2 = getFreq(prefR, l2, r2);
                ans.push_back(fL1 == fR1 && fL2 == fR2);
            } else if (r2 < l1) {
                // [l2, r2] and [l1, r1] are strictly disjoint.
                if (hasDiff(r2 + 1, l1 - 1)) {
                    ans.push_back(false);
                    continue;
                }
                auto fL1 = getFreq(prefL, l1, r1);
                auto fR1 = getFreq(prefR, l1, r1);
                auto fL2 = getFreq(prefL, l2, r2);
                auto fR2 = getFreq(prefR, l2, r2);
                ans.push_back(fL1 == fR1 && fL2 == fR2);
            } else {
                // Overlapping or nested intervals: union is [minL, maxR].
                auto fL = getFreq(prefL, minL, maxR);
                auto fR = getFreq(prefR, minL, maxR);
                if (fL != fR) {
                    ans.push_back(false);
                    continue;
                }

                auto fL1 = getFreq(prefL, l1, r1);
                auto fR2 = getFreq(prefR, l2, r2);

                // For L[l1..r1], any fixed positions in R[minL..maxR] outside [l2, r2]
                // must be matched by L[l1..r1] (minus what R[l2..r2] already covers).
                bool ok1 = checkSide(fL1, fR, fR2);
                bool ok2 = checkSide(fR2, fL, fL1);
                ans.push_back(ok1 && ok2);
            }
        }

        return ans;
    }
};