class LUPrefix {
private:
    int n;
    int prefix;
    vector<bool> uploaded;

public:
    LUPrefix(int n) : n(n), prefix(0), uploaded(n + 1, false) {}

    void upload(int video) {
        uploaded[video] = true;
    }

    int longest() {
        while (prefix + 1 <= n && uploaded[prefix + 1]) {
            ++prefix;
        }
        return prefix;
    }
};