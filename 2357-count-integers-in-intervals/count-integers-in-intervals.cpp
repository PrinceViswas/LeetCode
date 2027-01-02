class CountIntervals {
private:
    map<int, int> intervals;
    int total = 0;

public:
    CountIntervals() {}

    void add(int left, int right) {
        auto it = intervals.upper_bound(left);
        if (it != intervals.begin() && prev(it)->second >= left - 1) {
            --it;
        }

        int newLeft = left;
        int newRight = right;

        while (it != intervals.end() && it->first <= newRight + 1) {
            newLeft = min(newLeft, it->first);
            newRight = max(newRight, it->second);
            total -= (it->second - it->first + 1);
            it = intervals.erase(it);
        }

        intervals[newLeft] = newRight;
        total += (newRight - newLeft + 1);
    }

    int count() {
        return total;
    }
};