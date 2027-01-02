class FrequencyTracker {
private:
    unordered_map<int, int> numFreq;
    unordered_map<int, int> freqCount;

    void adjust(int number, int delta) {
        int oldFreq = numFreq[number];
        if (oldFreq > 0) {
            --freqCount[oldFreq];
        }
        int newFreq = oldFreq + delta;
        numFreq[number] = newFreq;
        if (newFreq > 0) {
            ++freqCount[newFreq];
        }
    }

public:
    FrequencyTracker() {}

    void add(int number) {
        adjust(number, 1);
    }

    void deleteOne(int number) {
        if (numFreq[number] > 0) {
            adjust(number, -1);
        }
    }

    bool hasFrequency(int frequency) {
        auto it = freqCount.find(frequency);
        return it != freqCount.end() && it->second > 0;
    }
};