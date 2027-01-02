class NestedIterator {
private:
    using It = vector<NestedInteger>::const_iterator;
    stack<pair<It, It>> stk;

    void advanceToInteger() {
        while (!stk.empty()) {
            auto& [cur, end] = stk.top();
            if (cur == end) {
                stk.pop();
                continue;
            }
            if (cur->isInteger()) {
                return;
            }
            const auto& nested = cur->getList();
            ++cur; // Advance past this list at the current depth before descending.
            if (!nested.empty()) {
                stk.emplace(nested.begin(), nested.end());
            }
        }
    }

public:
    NestedIterator(vector<NestedInteger>& nestedList) {
        if (!nestedList.empty()) {
            stk.emplace(nestedList.cbegin(), nestedList.cend());
        }
    }

    int next() {
        advanceToInteger();
        int val = stk.top().first->getInteger();
        ++stk.top().first;
        return val;
    }

    bool hasNext() {
        advanceToInteger();
        return !stk.empty();
    }
};