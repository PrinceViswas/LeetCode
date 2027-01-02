class Bitset {
private:
    int n;
    string bits;
    bool flipped = false;
    int onesCount = 0;

public:
    Bitset(int size) : n(size), bits(size, '0') {}

    void fix(int idx) {
        char actual = flipped ? (bits[idx] == '0' ? '1' : '0') : bits[idx];
        if (actual == '0') {
            bits[idx] = flipped ? '0' : '1';
            ++onesCount;
        }
    }

    void unfix(int idx) {
        char actual = flipped ? (bits[idx] == '0' ? '1' : '0') : bits[idx];
        if (actual == '1') {
            bits[idx] = flipped ? '1' : '0';
            --onesCount;
        }
    }

    void flip() {
        flipped = !flipped;
        onesCount = n - onesCount;
    }

    bool all() { return onesCount == n; }
    bool one() { return onesCount > 0; }
    int count() { return onesCount; }

    string toString() {
        if (!flipped) return bits;
        string res = bits;
        for (char& c : res) c = (c == '0' ? '1' : '0');
        return res;
    }
};