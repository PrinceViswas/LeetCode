class Solution {
public:
    bool isAdditiveNumber(string num) {
        int n = static_cast<int>(num.size());

        auto addStrings = [](const string& a, const string& b) -> string {
            string out;
            int i = static_cast<int>(a.size()) - 1;
            int j = static_cast<int>(b.size()) - 1;
            int carry = 0;
            while (i >= 0 || j >= 0 || carry) {
                int sum = carry;
                if (i >= 0) sum += a[i--] - '0';
                if (j >= 0) sum += b[j--] - '0';
                out.push_back(static_cast<char>('0' + (sum % 10)));
                carry = sum / 10;
            }
            reverse(out.begin(), out.end());
            return out;
        };

        auto dfs = [&](auto& self, int idx, const string& n1, const string& n2) -> bool {
            if (idx == n) return true;
            string sum = addStrings(n1, n2);
            if (num.compare(idx, sum.size(), sum) != 0) return false;
            return self(self, idx + static_cast<int>(sum.size()), n2, sum);
        };

        for (int len1 = 1; len1 <= n / 2; ++len1) {
            if (len1 > 1 && num[0] == '0') break;
            string n1 = num.substr(0, len1);

            for (int len2 = 1; n - len1 - len2 >= max(len1, len2); ++len2) {
                if (len2 > 1 && num[len1] == '0') break;
                string n2 = num.substr(len1, len2);

                if (dfs(dfs, len1 + len2, n1, n2)) return true;
            }
        }
        return false;
    }
};