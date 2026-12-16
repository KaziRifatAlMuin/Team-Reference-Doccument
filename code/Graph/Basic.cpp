void bfs(int node) {
    queue<int> q;
    q.push(node); vis[node]=1;
    while(q.size()) {
        int cur_ver=q.front(); q.pop();
        for(auto &child:g[cur_ver]) {
            if(vis[child])continue;
            q.push(child);
            vis[child]=1;
        }
    }
}
//dijkstra
vector<pair<int,int>> g[N];
void dijkstra(int source) {
    vector<ll> dis(N,inf);
    vector<bool> vis(N,0);
    set<pair<ll,int>> st; //weight,node but in graph node,weight
    st.insert({0,source});
    dis[source]=0;
    while(st.size()) {
        auto [wt,nd]=*st.begin();
        st.erase(st.begin());
        if(vis[nd])continue;
        vis[nd]=1;
        for(auto &child:g[nd]) {
            int cnd=child.first;
            ll cwt=child.second;
            if(dis[nd]+cwt<dis[cnd]) {
                dis[cnd]=cwt+dis[nd];
                st.insert({dis[cnd],cnd});
            }
        }
    }
}
// Bipartite Check
bool dfs(int u, int c, int& ct0, int& ct1){
    color[u] = c;
    if(c) ct1++;
    else ct0++;
    bool bipartite = true;
    for(auto v : G[u]){
        if(color[v] == -1){
            if(!dfs(v, !c, ct0, ct1)) bipartite = false;
        }
        else if(color[v] == color[u]) bipartite = false;
    }
    return bipartite;
}
// Cycle Check
bool dfs(int u, int par = -1){
    visited[u] = true;
    for(auto v : G[u]){
        if(visited[v] == true && v != par) return true;
        if(!visited[v] && dfs(v, u)) return true; // cycle check
    }
    return false;
}
// BFS
while(!q.empty()){
    auto[r,c,face,time] = q.front(); q.pop();
    if(r == n-1 && c == n-1 && face == 0){
        cout << time << "\n";
        break;
    }
    int nr = r + dr[face], nc = c + dc[face];
    if(!visited[r][c][(face+1)%4]){
        q.push({r, c, (face+1)%4, time+1});
        visited[r][c][(face+1)%4] = true;
    }
    if(nr < 0 || nr >= n || nc < 0 || nc >= n || s[nr][nc] == '#' || visited[nr][nc][face]) continue;
    q.push({nr, nc, face, time+1});
    visited[nr][nc][face] = true;
}
// DP on Trees
void dfs(int u, int par = -1){
    for(auto v : G[u]){
        if(v == par) continue;
        dfs(v, u);  // FIRST solve child's dp
        // THEN use child's dp to update parent u's dp
        // accumulate into dp[u][0] (when a_u = L[u]):
        dp[u][0] += max(
            dp[v][0] + abs(L[u] - L[v]),   // child picks L[v]
            dp[v][1] + abs(L[u] - R[v])    // child picks R[v]
        );
        // accumulate into dp[u][1] (when a_u = R[u]):
        dp[u][1] += max(
            dp[v][0] + abs(R[u] - L[v]),   // child picks L[v]
            dp[v][1] + abs(R[u] - R[v])    // child picks R[v]
        );
        // Update dp[u] using best from children  
        // assuming a_u is L[u] or R[u]
    }
}
// Floyd Warshall
for(int k = 0; k < n; k++){
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
        }
    }
}

// MST - Kruskal
int Find(int x) {
    if(parent[x] != x) parent[x] = Find(parent[x]);
    return parent[x];
}
void Union(int x, int y) {
    int root_x = Find(x);
    int root_y = Find(y);
    if(root_x != root_y){
        parent[root_x] = root_y;
    }
}
ll Kruskal(vector <tuple<ll,ll,ll>> edges) {
    vector <tuple<ll,ll,ll>> MST;
    sort(edges.begin(), edges.end());
    ll sum = 0;
    for(auto [w, u, v] : edges){
        if(Find(u) != Find(v)){
            MST.push_back({w, u, v});
            Union(u, v);
            sum += w;
        }
        if(MST.size() == n - 1) break;
    }
    if(MST.size() == n - 1) return sum;
    else return -1;
}
// Topological Sort - Kahn's Algorithm
void kahn_topological_sort(){   
    queue <int> q;
    for(int i = 0; i < n; i++){
        if(indegree[i] == 0) q.push(i);
    }
    while(!q.empty()){
        int u = q.front();
        q.pop();
        topo_order.push_back(u);
        for(auto v : G[u]){
            indegree[v]--;
            if(indegree[v] == 0) q.push(v);
        }
    }
}