class SmallestInfiniteSet {
private:
    int nextVal = 1;
    priority_queue<int, vector<int>, greater<int>> addedHeap;
    unordered_set<int> addedSet;

public:
    SmallestInfiniteSet() {}

    int popSmallest() {
        if (!addedHeap.empty()) {
            int val = addedHeap.top();
            addedHeap.pop();
            addedSet.erase(val);
            return val;
        }
        return nextVal++;
    }

    void addBack(int num) {
        if (num < nextVal && addedSet.insert(num).second) {
            addedHeap.push(num);
        }
    }
};