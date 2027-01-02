class Allocator {
private:
    vector<int> mem;

public:
    Allocator(int n) : mem(n, 0) {}

    int allocate(int size, int mID) {
        int n = static_cast<int>(mem.size());
        int run = 0;

        for (int i = 0; i < n; ++i) {
            if (mem[i] == 0) {
                ++run;
                if (run == size) {
                    int start = i - size + 1;
                    fill(mem.begin() + start, mem.begin() + i + 1, mID);
                    return start;
                }
            } else {
                run = 0;
            }
        }

        return -1;
    }

    int freeMemory(int mID) {
        int freed = 0;
        for (int& unit : mem) {
            if (unit == mID) {
                unit = 0;
                ++freed;
            }
        }
        return freed;
    }
};