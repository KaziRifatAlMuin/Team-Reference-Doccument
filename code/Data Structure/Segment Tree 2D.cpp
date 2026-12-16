// Nonempty n by m grid, 0-based, inclusive.
// Build/space O(nm). Update/query O(log n log m).
// Returns sum, min and first min (row, column).
struct SegTree2D {
    struct Node {
        ll sum = 0, mn = 0;
        int x = -1, y = -1;
    };
    int n, m;
    vector<vector<Node>> t;

    Node merge(Node a, Node b) const {
        if(a.x == -1) return b;
        if(b.x == -1) return a;
        if(tie(b.mn,b.x,b.y) < tie(a.mn,a.x,a.y))
            swap(a, b);
        a.sum += b.sum;
        return a;
    }
    SegTree2D(const vector<vector<ll>>& a) {
        n = a.size(), m = a[0].size();
        t.assign(2*n, vector<Node>(2*m));
        for(int i = 0; i < n; i++){
            auto& row = t[n+i];
            for(int j = 0; j < m; j++){
                ll v = a[i][j];
                row[m+j] = {v, v, i, j};
            }
            for(int j = m-1; j; j--)
                row[j] = merge(row[2*j], row[2*j+1]);
        }
        for(int i = n-1; i; i--)
            for(int j = 1; j < 2*m; j++)
                t[i][j] = merge(t[2*i][j], t[2*i+1][j]);
    }
    void update(int x, int y, ll v) { // a[x][y] = v
        t[n+x][m+y] = {v, v, x, y};
        for(int i = n+x; i; i /= 2){
            int k = m+y;
            if(i < n)
                t[i][k] = merge(t[2*i][k], t[2*i+1][k]);
            for(int j = k/2; j; j /= 2)
                t[i][j] = merge(t[i][2*j], t[i][2*j+1]);
        }
    }
    Node cols(int i, int l, int r) const {
        Node ans;
        for(l += m, r += m; l <= r; l /= 2, r /= 2){
            if(l & 1) ans = merge(ans, t[i][l++]);
            if(!(r & 1)) ans = merge(ans, t[i][r--]);
        }
        return ans;
    }
    // Rows [x1,x2], columns [y1,y2].
    Node query(int x1, int y1, int x2, int y2) const {
        Node ans;
        int l = n+x1, r = n+x2;
        for(; l <= r; l /= 2, r /= 2){
            if(l & 1) ans = merge(ans, cols(l++,y1,y2));
            if(!(r & 1)) ans = merge(ans, cols(r--,y1,y2));
        }
        return ans;
    }
};