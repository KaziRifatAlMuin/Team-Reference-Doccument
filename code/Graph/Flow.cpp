// Complexity: O(E * sqrt(V)) time, O(V + E) space
struct MaxFlow {
    struct Edge {
        int to, rev, cap;
    };
    int n;
    vector<vector<Edge>> adj;
    vector<int> level, ptr;
    MaxFlow(int n) : n(n), adj(n), level(n), ptr(n) {}
    void addEdge(int u, int v, int cap) {
        Edge a = {v, (int)adj[v].size(), cap};
        Edge b = {u, (int)adj[u].size(), 0};
        adj[u].push_back(a);
        adj[v].push_back(b);
    }
    // Build level graph using BFS
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        q.push(s);
        level[s] = 0;
        while(!q.empty()) {
            int u = q.front();
            q.pop();
            for(auto &e : adj[u]) {
                if(e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }
    // Send flow through level graph
    int dfs(int u, int t, int pushed) {
        if(!pushed) return 0;
        if(u == t) return pushed;
        for(int &cid = ptr[u]; cid < (int)adj[u].size(); cid++) {
            Edge &e = adj[u][cid];
            if(e.cap > 0 && level[e.to] == level[u] + 1) {
                int tr = dfs(e.to, t, min(pushed, e.cap));
                if(!tr) continue;
                e.cap -= tr;
                adj[e.to][e.rev].cap += tr;
                return tr;
            }
        }
        return 0;
    }
    // Calculate maximum flow
    int maxflow(int s, int t) {
        int flow = 0;
        while(bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while(int pushed = dfs(s, t, INT_MAX))
                flow += pushed;
        }
        return flow;
    }
};
void solve() {
    int n, m, e;
    cin >> n >> m >> e;
    int S = 0, T = n + m + 1;
    MaxFlow mf(T + 1);
    // Source -> Left partition (capacity 1)
    for(int i = 1; i <= n; i++)
        mf.addEdge(S, i, 1);
    // Right partition -> Sink (capacity 1)
    for(int i = 1; i <= m; i++)
        mf.addEdge(n + i, T, 1);
    // Allowed connections: Left u -> Right v
    while(e--) {
        int u, v;
        cin >> u >> v;
        mf.addEdge(u, n + v, 1);
    }
    cout << mf.maxflow(S, T) << '\n';
}