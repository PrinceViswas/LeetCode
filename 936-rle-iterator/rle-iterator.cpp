class RLEIterator {
private:
    vector<int> data;
    size_t idx = 0;

public:
    RLEIterator(vector<int>& encoding) : data(move(encoding)) {}

    int next(int n) {
        while (idx < data.size()) {
            if (n <= data[idx]) {
                data[idx] -= n;
                return data[idx + 1];
            }
            n -= data[idx];
            idx += 2;
        }
        return -1;
    }
};