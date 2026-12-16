struct P {
    ll x, y;
    int id;
    P(ll x = 0, ll y = 0) : x(x), y(y) {}
    P operator+(const P& o) const {
        return P(x + o.x, y + o.y);
    }
    P operator-(const P& o) const {
        return P(x - o.x, y - o.y);
    }
    bool operator==(const P& o) const {
        return x == o.x && y == o.y;
    }
    bool operator<(const P& o) const {
        return x != o.x ? x < o.x : y < o.y;
    }
};
// ---------- Basic functions ----------
ll cross(P a, P b) {
    return a.x * b.y - a.y * b.x;
}
ll dot(P a, P b) {
    return a.x * b.x + a.y * b.y;
}
ll cross(P o, P a, P b) {
    return cross(a - o, b - o); // >0 : o->a->b turns left
}
ll dist2(P a, P b) {
    return dot(a - b, a - b); // squared distance (exact)
}
ld dist(P a, P b) {
    return sqrtl((ld)dist2(a, b));
}
int sgn(ll v) {
    return (v > 0) - (v < 0);
}
int orient(P a, P b, P c) {
    return sgn(cross(a, b, c)); // 1 = ccw, -1 = cw, 0 = collinear
}
int pointSide(P a, P b, P c) { // point c position on line a->b 1(above) -1(below) 0(on)
    if(b < a) swap(a, b);
    return sgn(cross(a, b, c));
}
vector<P> CCW_srt(vector<P>& a, P p) { // angular sort wrt to point p
    sort(a.begin(), a.end(), [&](P x, P y) {
        return cross(p, x, y) > 0;
    });
    return a;
}
// ---------- Convex hull (Andrew's monotone chain) ----------
// Returns hull in counter-clockwise order, no duplicate points,
// collinear points on edges are removed. O(n log n)
vector<P> convexHull(vector<P> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    int n = p.size();
    if(n <= 2) return p;
    vector<P> h(2 * n);
    int k = 0;
    for(int i = 0; i < n; i++) { // lower hull
        while(k >= 2 && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    for(int i = n - 2, t = k + 1; i >= 0; i--) { // upper hull
        while(k >= t && cross(h[k - 2], h[k - 1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}
// ---------- Polygon helpers ----------
ll area2(const vector<P>& p) { // twice the area (exact integer)
    ll s = 0;
    int n = p.size();
    for(int i = 0; i < n; i++) s += cross(p[i], p[(i + 1) % n]);
    return llabs(s);
}
ld perimeter(const vector<P>& p) {
    ld s = 0;
    int n = p.size();
    for(int i = 0; i < n; i++) s += dist(p[i], p[(i + 1) % n]);
    return s;
}
// For every hull edge i, returns {first, second} antipodal vertices.
// second = -1 if there is only one. O(h)
vector<array<int,2>> antipodal(const vector<P>& h) {
    int n = h.size();
    vector<array<int,2>> res(n, {0, -1});
    if(n < 3) return res;
    int k = 1;
    for(int i = 0; i < n; i++) {
        P u = h[i], v = h[(i + 1) % n];
        while(cross(u, v, h[(k + 1) % n]) > cross(u, v, h[k])) k = (k + 1) % n;
        res[i][0] = k;
        int nx = (k + 1) % n;
        if(cross(u, v, h[nx]) == cross(u, v, h[k])) res[i][1] = nx; // parallel edge k -> k+1
    }
    return res;
}
// Squared distance of the farthest pair of points. O(h)
// h must be the output of convexHull() (CCW, no collinear points)
ll diameter2(const vector<P>& h) {
    int n = h.size();
    if(n == 1) return 0;
    if(n == 2) return dist2(h[0], h[1]);
    auto ap = antipodal(h);
    ll best = 0;
    for(int i = 0; i < n; i++) {
        P u = h[i], v = h[(i + 1) % n];
        for(int t = 0; t < 2; t++) {
            if(ap[i][t] == -1) continue;
            P w = h[ap[i][t]];
            best = max(best, max(dist2(u, w), dist2(v, w)));
        }
    }
    return best;
}
// ---------- Point / segment tests ----------
bool onSegment(P a, P b, P c) { // is c on segment ab ?
    return cross(a, b, c) == 0 &&
           min(a.x, b.x) <= c.x && c.x <= max(a.x, b.x) &&
           min(a.y, b.y) <= c.y && c.y <= max(a.y, b.y);
}
bool segIntersect(P a, P b, P c, P d) { // do segments ab and cd touch ?
    int o1 = orient(a, b, c), o2 = orient(a, b, d);
    int o3 = orient(c, d, a), o4 = orient(c, d, b);
    if(o1 != o2 && o3 != o4) return true;
    return onSegment(a, b, c) || onSegment(a, b, d) ||
           onSegment(c, d, a) || onSegment(c, d, b);
}
// point inside or on border of a CCW convex polygon (hull), O(n)
bool insideConvex(const vector<P>& h, P q) {
    int n = h.size();
    for(int i = 0; i < n; i++)
        if(cross(h[i], h[(i + 1) % n], q) < 0) return false;
    return true;
}