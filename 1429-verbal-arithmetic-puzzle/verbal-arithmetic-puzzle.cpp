class Solution {
public:
    bool isSolvable(vector<string>& words, string result) {
        int max_len = static_cast<int>(result.size());
        for (const auto& w : words) {
            if (static_cast<int>(w.size()) > max_len) return false;
            max_len = max(max_len, static_cast<int>(w.size()));
        }

        unordered_set<char> leading;
        for (const auto& w : words) if (w.size() > 1) leading.insert(w[0]);
        if (result.size() > 1) leading.insert(result[0]);

        vector<char> letters;
        unordered_set<char> seen;
        for (int col = 0; col < max_len; ++col) {
            for (const auto& w : words) {
                if (col < static_cast<int>(w.size())) {
                    char c = w[w.size() - 1 - col];
                    if (seen.insert(c).second) letters.push_back(c);
                }
            }
            if (col < static_cast<int>(result.size())) {
                char c = result[result.size() - 1 - col];
                if (seen.insert(c).second) letters.push_back(c);
            }
        }

        int char_to_digit[256];
        fill(begin(char_to_digit), end(char_to_digit), -1);
        bool used[10] = {false};

        auto can_check_col = [&](int col) -> bool {
            int carry = 0;
            for (int c = 0; c <= col; ++c) {
                int sum = carry;
                for (const auto& w : words) {
                    if (c < static_cast<int>(w.size())) {
                        int d = char_to_digit[static_cast<unsigned char>(w[w.size() - 1 - c])];
                        if (d == -1) return true;
                        sum += d;
                    }
                }
                if (c < static_cast<int>(result.size())) {
                    int d = char_to_digit[static_cast<unsigned char>(result[result.size() - 1 - c])];
                    if (d == -1) return true;
                    if (sum % 10 != d) return false;
                    carry = sum / 10;
                } else {
                    if (sum % 10 != 0) return false;
                    carry = sum / 10;
                }
            }
            if (col == max_len - 1 && carry != 0) return false;
            return true;
        };

        auto dfs = [&](auto& self, int idx) -> bool {
            if (idx == static_cast<int>(letters.size())) {
                int carry = 0;
                for (int col = 0; col < max_len; ++col) {
                    int sum = carry;
                    for (const auto& w : words) {
                        if (col < static_cast<int>(w.size())) {
                            sum += char_to_digit[static_cast<unsigned char>(w[w.size() - 1 - col])];
                        }
                    }
                    int r_digit = (col < static_cast<int>(result.size()))
                        ? char_to_digit[static_cast<unsigned char>(result[result.size() - 1 - col])]
                        : 0;
                    if (sum % 10 != r_digit) return false;
                    carry = sum / 10;
                }
                return carry == 0;
            }

            char ch = letters[idx];
            for (int d = 0; d <= 9; ++d) {
                if (used[d]) continue;
                if (d == 0 && leading.count(ch)) continue;
                used[d] = true;
                char_to_digit[static_cast<unsigned char>(ch)] = d;

                // Prune once all chars in the current rightmost completed columns are assigned
                bool ok = true;
                for (int col = 0; col < max_len; ++col) {
                    bool complete = true;
                    for (const auto& w : words) {
                        if (col < static_cast<int>(w.size()) &&
                            char_to_digit[static_cast<unsigned char>(w[w.size() - 1 - col])] == -1) {
                            complete = false;
                            break;
                        }
                    }
                    if (complete && col < static_cast<int>(result.size()) &&
                        char_to_digit[static_cast<unsigned char>(result[result.size() - 1 - col])] == -1) {
                        complete = false;
                    }
                    if (complete && !can_check_col(col)) {
                        ok = false;
                        break;
                    }
                }

                if (ok && self(self, idx + 1)) return true;

                char_to_digit[static_cast<unsigned char>(ch)] = -1;
                used[d] = false;
            }
            return false;
        };

        return dfs(dfs, 0);
    }
};