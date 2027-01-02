class NumberContainers {
private:
    unordered_map<int, int> indexToNum;
    unordered_map<int, priority_queue<int, vector<int>, greater<int>>> numToHeap;

public:
    NumberContainers() {}

    void change(int index, int number) {
        indexToNum[index] = number;
        numToHeap[number].push(index);
    }

    int find(int number) {
        auto it = numToHeap.find(number);
        if (it == numToHeap.end()) return -1;
        auto& pq = it->second;
        while (!pq.empty()) {
            int idx = pq.top();
            auto cur = indexToNum.find(idx);
            if (cur != indexToNum.end() && cur->second == number) {
                return idx;
            }
            pq.pop();
        }
        return -1;
    }
};