class Bank {
private:
    vector<long long> balance;

    bool valid(int account) const {
        return account >= 1 && account < static_cast<int>(balance.size());
    }

public:
    Bank(vector<long long>& balance) : balance(balance.size() + 1, 0) {
        for (size_t i = 0; i < balance.size(); ++i) {
            this->balance[i + 1] = balance[i];
        }
    }

    bool transfer(int account1, int account2, long long money) {
        if (!valid(account1) || !valid(account2) || balance[account1] < money) {
            return false;
        }
        balance[account1] -= money;
        balance[account2] += money;
        return true;
    }

    bool deposit(int account, long long money) {
        if (!valid(account)) return false;
        balance[account] += money;
        return true;
    }

    bool withdraw(int account, long long money) {
        if (!valid(account) || balance[account] < money) return false;
        balance[account] -= money;
        return true;
    }
};