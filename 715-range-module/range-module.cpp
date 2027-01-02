class RangeModule {
private:
    map<int, int> intervals; // maps start -> end for disjoint, non-adjacent [start, end)

public:
    RangeModule() {}

    void addRange(int left, int right) {
        if (left >= right) return;

        auto it = intervals.upper_bound(left);
        if (it != intervals.begin()) {
            auto prevIt = prev(it);
            if (prevIt->second >= left) { // overlaps or touches [left, right)
                it = prevIt;
            }
        }

        int newLeft = left;
        int newRight = right;
        while (it != intervals.end() && it->first <= newRight) {
            newLeft = min(newLeft, it->first);
            newRight = max(newRight, it->second);
            it = intervals.erase(it);
        }

        intervals[newLeft] = newRight;
    }

    bool queryRange(int left, int right) {
        if (left >= right) return true;

        auto it = intervals.upper_bound(left);
        if (it == intervals.begin()) return false;
        --it;
        return it->first <= left && right <= it->second;
    }

    void removeRange(int left, int right) {
        if (left >= right) return;

        auto it = intervals.upper_bound(left);
        if (it != intervals.begin()) {
            auto prevIt = prev(it);
            if (prevIt->second > left) { // overlaps on the left side
                it = prevIt;
            }
        }

        int keepLeft = -1, keepLeftEnd = -1;
        int keepRight = -1, keepRightEnd = -1;

        while (it != intervals.end() && it->first < right) {
            if (it->first < left) {
                keepLeft = it->first;
                keepLeftEnd = left;
            }
            if (it->second > right) {
                keepRight = right;
                keepRightEnd = it->second;
            }
            it = intervals.erase(it);
        }

        if (keepLeft != -1) {
            intervals[keepLeft] = keepLeftEnd;
        }
        if (keepRight != -1) {
            intervals[keepRight] = keepRightEnd;
        }
    }
};