class CustomStack {
private:
    int maxSize;
    vector<int> stk;
    vector<int> inc;

public:
    CustomStack(int maxSize) : maxSize(maxSize) {}

    void push(int x) {
        if (static_cast<int>(stk.size()) < maxSize) {
            stk.push_back(x);
            inc.push_back(0);
        }
    }

    int pop() {
        if (stk.empty()) {
            return -1;
        }
        int i = static_cast<int>(stk.size()) - 1;
        int res = stk[i] + inc[i];
        if (i > 0) {
            inc[i - 1] += inc[i];
        }
        stk.pop_back();
        inc.pop_back();
        return res;
    }

    void increment(int k, int val) {
        if (stk.empty() || k <= 0) {
            return;
        }
        int idx = min(k, static_cast<int>(stk.size())) - 1;
        inc[idx] += val;
    }
};