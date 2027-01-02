class CombinationIterator {
private:
    string chars;
    int len;
    vector<int> idx;
    bool finished = false;

public:
    CombinationIterator(string characters, int combinationLength)
        : chars(move(characters)), len(combinationLength), idx(combinationLength) {
        for (int i = 0; i < len; ++i) {
            idx[i] = i;
        }
    }

    string next() {
        string current;
        current.reserve(len);
        for (int i : idx) {
            current.push_back(chars[i]);
        }

        int pos = len - 1;
        int n = static_cast<int>(chars.size());
        while (pos >= 0 && idx[pos] == n - len + pos) {
            --pos;
        }

        if (pos < 0) {
            finished = true;
        } else {
            ++idx[pos];
            for (int i = pos + 1; i < len; ++i) {
                idx[i] = idx[i - 1] + 1;
            }
        }

        return current;
    }

    bool hasNext() {
        return !finished;
    }
};