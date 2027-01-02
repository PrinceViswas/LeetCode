class PeekingIterator : public Iterator {
private:
    bool hasCached;
    int cachedValue;

    void fillCache() {
        if (!hasCached && Iterator::hasNext()) {
            cachedValue = Iterator::next();
            hasCached = true;
        }
    }

public:
    PeekingIterator(const vector<int>& nums) : Iterator(nums) {
        hasCached = false;
        cachedValue = 0;
        fillCache();
    }

    int peek() {
        fillCache();
        return cachedValue;
    }

    int next() {
        fillCache();
        int ret = cachedValue;
        hasCached = false;
        return ret;
    }

    bool hasNext() const {
        return hasCached || Iterator::hasNext();
    }
};