class Solution {
public:
    int minOperations(int n, int m) {
        int maxV = 10000;
        vector<bool> isPrime(maxV, true);
        isPrime[0] = isPrime[1] = false;
        for (int i = 2; i * i < maxV; ++i) {
            if (isPrime[i]) {
                for (int j = i * i; j < maxV; j += i) isPrime[j] = false;
            }
        }
        if (isPrime[n] || isPrime[m]) return -1;

        string s = to_string(n);
        int len = s.size();
        vector<long long> dist(maxV, LLONG_MAX);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

        dist[n] = n;
        pq.push({n, n});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            if (u == m) return static_cast<int>(d);

            string cur = to_string(u);
            for (int i = 0; i < len; ++i) {
                for (int delta : {-1, 1}) {
                    int nd = (cur[i] - '0') + delta;
                    if (nd < 0 || nd > 9) continue;
                    string nxtStr = cur;
                    nxtStr[i] = char('0' + nd);
                    int v = stoi(nxtStr);
                    if (isPrime[v]) continue;
                    if (d + v < dist[v]) {
                        dist[v] = d + v;
                        pq.push({dist[v], v});
                    }
                }
            }
        }
        return -1;
    }
};