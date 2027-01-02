class Solution {
public:
    vector<string> braceExpansionII(string expression) {
        int idx = 0;

        auto parseExpr = [&](auto& self) -> set<string> {
            set<string> union_set;
            set<string> cur_product = {""};

            while (idx < static_cast<int>(expression.size())) {
                char c = expression[idx];
                if (c == '{') {
                    ++idx;
                    set<string> inner = self(self);
                    set<string> next_product;
                    for (const auto& a : cur_product) {
                        for (const auto& b : inner) next_product.insert(a + b);
                    }
                    cur_product.swap(next_product);
                } else if (c == ',') {
                    union_set.insert(cur_product.begin(), cur_product.end());
                    cur_product = {""};
                    ++idx;
                } else if (c == '}') {
                    ++idx;
                    break;
                } else {
                    int start = idx;
                    while (idx < static_cast<int>(expression.size()) && isalpha(static_cast<unsigned char>(expression[idx]))) {
                        ++idx;
                    }
                    string lit = expression.substr(start, idx - start);
                    set<string> next_product;
                    for (const auto& a : cur_product) next_product.insert(a + lit);
                    cur_product.swap(next_product);
                }
            }
            union_set.insert(cur_product.begin(), cur_product.end());
            return union_set;
        };

        set<string> ans = parseExpr(parseExpr);
        return vector<string>(ans.begin(), ans.end());
    }
};