class MyCalendarTwo {
    map<int, int> delta;
public:
    MyCalendarTwo() {}

    bool book(int start, int end) {
        ++delta[start];
        --delta[end];
        int active = 0;
        for (const auto& [pos, d] : delta) {
            active += d;
            if (active > 2) {
                --delta[start];
                ++delta[end];
                if (delta[start] == 0) delta.erase(start);
                if (delta[end] == 0) delta.erase(end);
                return false;
            }
        }
        return true;
    }
};