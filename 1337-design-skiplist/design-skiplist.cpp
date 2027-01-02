class Skiplist {
private:
    static constexpr int MAX_LEVEL = 16;
    struct Node {
        int val;
        vector<Node*> forward;
        Node(int v, int level) : val(v), forward(level, nullptr) {}
    };

    Node* head;
    int level;
    mt19937 rng;

    int randomLevel() {
        int lvl = 1;
        while (lvl < MAX_LEVEL && (rng() & 1)) {
            ++lvl;
        }
        return lvl;
    }

public:
    Skiplist() : head(new Node(-1, MAX_LEVEL)), level(1), rng(random_device{}()) {}

    bool search(int target) {
        Node* cur = head;
        for (int i = level - 1; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->val < target) {
                cur = cur->forward[i];
            }
        }
        cur = cur->forward[0];
        return cur != nullptr && cur->val == target;
    }

    void add(int num) {
        vector<Node*> update(MAX_LEVEL, head);
        Node* cur = head;
        for (int i = level - 1; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->val < num) {
                cur = cur->forward[i];
            }
            update[i] = cur;
        }

        int newLevel = randomLevel();
        if (newLevel > level) {
            for (int i = level; i < newLevel; ++i) {
                update[i] = head;
            }
            level = newLevel;
        }

        Node* node = new Node(num, newLevel);
        for (int i = 0; i < newLevel; ++i) {
            node->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = node;
        }
    }

    bool erase(int num) {
        vector<Node*> update(MAX_LEVEL, nullptr);
        Node* cur = head;
        for (int i = level - 1; i >= 0; --i) {
            while (cur->forward[i] && cur->forward[i]->val < num) {
                cur = cur->forward[i];
            }
            update[i] = cur;
        }

        Node* target = cur->forward[0];
        if (!target || target->val != num) {
            return false;
        }

        for (int i = 0; i < level; ++i) {
            if (update[i]->forward[i] != target) break;
            update[i]->forward[i] = target->forward[i];
        }
        delete target;

        while (level > 1 && head->forward[level - 1] == nullptr) {
            --level;
        }
        return true;
    }
};