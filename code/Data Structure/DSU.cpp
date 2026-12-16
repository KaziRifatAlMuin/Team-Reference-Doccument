class dsu {
    private:
    vector<int> par, sz;
    public: //1 base index
    dsu(int n) {
        par = vector<int>(n+5);
        iota(par.begin(), par.end(), 0);
        sz = vector<int>(n+5, 1);
    }
    int find(int u) {
        if (par[u] != par[par[u]]) par[u] = find(par[par[u]]);
        return par[u];
    }
    bool connected(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return true;
        return false;
    }
    void join(int u, int v) {
        u = find(u);
        v = find(v);
        if (u == v) return ;
        if (sz[u] <= sz[v]) {
            sz[v] += sz[u];
            par[u] = v;
        } else {
            sz[u] += sz[v];
            par[v] = u;
        }
    }
};
// Sparse DSU: Supports arbitrary integer indices without preallocating an array
class SparseDSU {
    private:
    map<int, int> parent;
    map<int, int> size;
    public:
    int find(int x) {
        if (!parent.count(x)) {
            parent[x] = x;
            size[x] = 1;
            return x;
        }
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    void unite(int a, int b) {
        int pa = find(a), pb = find(b);
        if (pa == pb) return;
        if (size[pa] < size[pb]) swap(pa, pb);
        parent[pb] = pa;
        size[pa] += size[pb];
    }
};