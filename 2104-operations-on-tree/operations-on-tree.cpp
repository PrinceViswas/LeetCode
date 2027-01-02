class LockingTree {
private:
    int n;
    vector<int> parent;
    vector<int> lockedBy;
    vector<vector<int>> children;

    bool hasLockedDescendant(int u) const {
        for (int v : children[u]) {
            if (lockedBy[v] != -1 || hasLockedDescendant(v)) {
                return true;
            }
        }
        return false;
    }

    void unlockDescendants(int u) {
        for (int v : children[u]) {
            lockedBy[v] = -1;
            unlockDescendants(v);
        }
    }

public:
    LockingTree(vector<int>& parent)
        : n(static_cast<int>(parent.size())),
          parent(parent),
          lockedBy(n, -1),
          children(n) {
        for (int i = 1; i < n; ++i) {
            children[parent[i]].push_back(i);
        }
    }

    bool lock(int num, int user) {
        if (lockedBy[num] != -1) return false;
        lockedBy[num] = user;
        return true;
    }

    bool unlock(int num, int user) {
        if (lockedBy[num] != user) return false;
        lockedBy[num] = -1;
        return true;
    }

    bool upgrade(int num, int user) {
        if (lockedBy[num] != -1) return false;
        for (int anc = parent[num]; anc != -1; anc = parent[anc]) {
            if (lockedBy[anc] != -1) return false;
        }
        if (!hasLockedDescendant(num)) return false;

        unlockDescendants(num);
        lockedBy[num] = user;
        return true;
    }
};