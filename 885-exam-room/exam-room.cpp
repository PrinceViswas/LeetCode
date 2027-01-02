class ExamRoom {
private:
    struct Segment {
        int start;
        int end;
        int n;
        int dist;
        int seat;

        Segment(int s, int e, int n) : start(s), end(e), n(n) {
            if (start == -1) {
                seat = 0;
                dist = end;
            } else if (end == n) {
                seat = n - 1;
                dist = n - 1 - start;
            } else {
                seat = start + (end - start) / 2;
                dist = seat - start;
            }
        }

        bool operator<(const Segment& other) const {
            if (dist != other.dist) return dist < other.dist;
            return seat > other.seat; // smaller seat index wins ties
        }
    };

    int n;
    priority_queue<Segment> pq;
    unordered_map<int, int> leftOf;
    unordered_map<int, int> rightOf;

    void addSegment(int s, int e) {
        pq.emplace(s, e, n);
        rightOf[s] = e;
        leftOf[e] = s;
    }

public:
    ExamRoom(int n) : n(n) {
        addSegment(-1, n);
    }

    int seat() {
        Segment cur = pq.top();
        while (rightOf[cur.start] != cur.end || leftOf[cur.end] != cur.start) {
            pq.pop();
            cur = pq.top();
        }
        pq.pop();

        int p = cur.seat;
        addSegment(cur.start, p);
        addSegment(p, cur.end);
        return p;
    }

    void leave(int p) {
        int l = leftOf[p];
        int r = rightOf[p];
        leftOf.erase(p);
        rightOf.erase(p);
        addSegment(l, r);
    }
};