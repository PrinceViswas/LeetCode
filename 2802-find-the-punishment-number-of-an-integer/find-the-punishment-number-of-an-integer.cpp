class Solution {
public:
    bool canSplit(const string& s, int idx, int target, int cur_sum) {
        if (idx == static_cast<int>(s.size())) {
            return cur_sum == target;
        }
        if (cur_sum > target) return false;

        int val = 0;
        for (int i = idx; i < static_cast<int>(s.size()); ++i) {
            val = val * 10 + (s[i] - '0');
            if (cur_sum + val > target) break;
            if (canSplit(s, i + 1, target, cur_sum + val)) {
                return true;
            }
        }
        return false;
    }

    int punishmentNumber(int n) {
        int total = 0;
        for (int i = 1; i <= n; ++i) {
            string sq = to_string(i * i);
            if (canSplit(sq, 0, i, 0)) {
                total += i * i;
            }
        }
        return total;
    }
};