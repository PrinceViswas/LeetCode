class Graph {
private:
    int n;
    vector<vector<pair<int, int>>> adj;

public:
    Graph(int n, vector<vector<int>>& edges) : n(n), adj(n) {
        for (const auto& e : edges) {
            adj[e[0]].push_back({e[1], e[2]});
        }
    }

    void addEdge(vector<int> edge) {
        adj[edge[0]].push_back({edge[1], edge[2]});
    }

    int shortestPath(int node1, int node2) {
        const long long INF = numeric_limits<long long>::max() / 4;
        vector<long long> dist(n, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

        dist[node1] = 0;
        pq.push({0, node1});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > dist[u]) continue;
            if (u == node2) return static_cast<int>(d);

            for (const auto& [v, cost] : adj[u]) {
                long long nd = d + cost;
                if (nd < dist[v]) {
                    dist[v] = nd;
                    pq.push({nd, v});
                }
            }
        }

        return -1;
    }
};