class DinnerPlates {
private:
    int capacity;
    vector<vector<int>> stacks;
    set<int> avail; // indices of stacks with size < capacity

    void trimEmptyStacks() {
        while (!stacks.empty() && stacks.back().empty()) {
            avail.erase(static_cast<int>(stacks.size()) - 1);
            stacks.pop_back();
        }
    }

public:
    DinnerPlates(int capacity) : capacity(capacity) {}

    void push(int val) {
        if (avail.empty()) {
            int idx = static_cast<int>(stacks.size());
            stacks.push_back({val});
            if (capacity > 1) {
                avail.insert(idx);
            }
        } else {
            int idx = *avail.begin();
            stacks[idx].push_back(val);
            if (static_cast<int>(stacks[idx].size()) == capacity) {
                avail.erase(idx);
            }
        }
    }

    int pop() {
        trimEmptyStacks();
        if (stacks.empty()) return -1;
        int idx = static_cast<int>(stacks.size()) - 1;
        return popAtStack(idx);
    }

    int popAtStack(int index) {
        if (index < 0 || index >= static_cast<int>(stacks.size()) || stacks[index].empty()) {
            return -1;
        }
        int val = stacks[index].back();
        stacks[index].pop_back();
        avail.insert(index);
        if (index == static_cast<int>(stacks.size()) - 1) {
            trimEmptyStacks();
        }
        return val;
    }
};