class MyLinkedList {
private:
    struct Node {
        int val;
        Node* prev;
        Node* next;
        Node(int v = 0, Node* p = nullptr, Node* n = nullptr)
            : val(v), prev(p), next(n) {}
    };

    Node* head;
    Node* tail;
    int size;

    Node* getNode(int index) const {
        if (index < 0 || index >= size) {
            return nullptr;
        }
        Node* cur;
        if (index < size - index) {
            cur = head->next;
            for (int i = 0; i < index; ++i) {
                cur = cur->next;
            }
        } else {
            cur = tail->prev;
            for (int i = 0; i < size - 1 - index; ++i) {
                cur = cur->prev;
            }
        }
        return cur;
    }

public:
    MyLinkedList() {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
        size = 0;
    }

    int get(int index) {
        Node* node = getNode(index);
        return node ? node->val : -1;
    }

    void addAtHead(int val) {
        addAtIndex(0, val);
    }

    void addAtTail(int val) {
        addAtIndex(size, val);
    }

    void addAtIndex(int index, int val) {
        if (index < 0 || index > size) {
            return;
        }
        Node* succ = (index == size) ? tail : getNode(index);
        Node* pred = succ->prev;
        Node* node = new Node(val, pred, succ);
        pred->next = node;
        succ->prev = node;
        ++size;
    }

    void deleteAtIndex(int index) {
        Node* node = getNode(index);
        if (!node) {
            return;
        }
        Node* pred = node->prev;
        Node* succ = node->next;
        pred->next = succ;
        succ->prev = pred;
        delete node;
        --size;
    }
};