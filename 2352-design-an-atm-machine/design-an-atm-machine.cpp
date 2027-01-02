class ATM {
private:
    static constexpr array<long long, 5> denom = {20, 50, 100, 200, 500};
    array<long long, 5> counts = {0, 0, 0, 0, 0};

public:
    ATM() {}

    void deposit(vector<int> banknotesCount) {
        for (int i = 0; i < 5; ++i) {
            counts[i] += banknotesCount[i];
        }
    }

    vector<int> withdraw(int amount) {
        long long rem = amount;
        array<long long, 5> used = {0, 0, 0, 0, 0};

        for (int i = 4; i >= 0; --i) {
            long long take = min(counts[i], rem / denom[i]);
            used[i] = take;
            rem -= take * denom[i];
        }

        if (rem != 0) return {-1};

        vector<int> res(5);
        for (int i = 0; i < 5; ++i) {
            counts[i] -= used[i];
            res[i] = static_cast<int>(used[i]);
        }
        return res;
    }
};