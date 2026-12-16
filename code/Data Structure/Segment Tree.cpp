// 0-based. Build O(n), update/query O(log n).
// Ties use the smallest index.
struct SegTree {
    struct Node {
        ll sum = 0, mn = 0, mx = 0;
        int lo = -1, hi = -1; // min/max indices
    };
    int n; vector<Node> t;
    Node merge(Node a, Node b) const {
        if(a.lo == -1) return b;
        if(b.lo == -1) return a;
        Node c;
        c.sum = a.sum + b.sum;
        c.mn = min(a.mn, b.mn);
        c.mx = max(a.mx, b.mx);
        c.lo = a.mn <= b.mn ? a.lo : b.lo;
        c.hi = a.mx >= b.mx ? a.hi : b.hi;
        return c;
    }
    SegTree(const vector<ll>& a) {
        n = 1;
        while(n < (int)a.size()) n *= 2;
        t.resize(2*n);
        for(int i = 0; i < (int)a.size(); i++){
            ll x = a[i];
            t[n+i] = {x, x, x, i, i};
        }
        for(int i = n-1; i; i--)
            t[i] = merge(t[2*i], t[2*i+1]);
    }
    void update(int i, ll x) { // a[i] = x
        t[n+i] = {x, x, x, i, i};
        for(i = (n+i)/2; i; i /= 2)
            t[i] = merge(t[2*i], t[2*i+1]);
    }
    void add(int i, ll x) { // a[i] += x
        update(i, t[n+i].sum + x);
    }
    Node query(int l, int r) const { // [l,r]
        Node a, b;
        for(l += n, r += n; l <= r; l /= 2, r /= 2){
            if(l & 1) a = merge(a, t[l++]);
            if(!(r & 1)) b = merge(t[r--], b);
        }
        return merge(a, b);
    }
    Node halfOpen(int l, int r) const { // [l,r)
        Node a, b;
        for(l += n, r += n; l < r; l /= 2, r /= 2){
            if(l & 1) a = merge(a, t[l++]);
            if(r & 1) b = merge(t[--r], b);
        }
        return merge(a, b);
    }
};