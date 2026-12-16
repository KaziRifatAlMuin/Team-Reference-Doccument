//cal and manipulation in a range in O(logn)
ll rangeand(ll l,ll h) {
    while(h>l) h=h&(h-1);
    return h;
}
// cal or in a range l to h
ll rangeor(ll l,ll h) {
    ll ans=h;
    for(int i=32;i>=0;i--) {
        bool b1=(1ll<<i)&l;
        bool b2=(1ll<<i)&h;
        if(b1^b2) {
            ans|=((1ll<<i)-1ll);
            break;
        }
    }
    return ans;
}
// cal xor in a range l to h
int xor_0_n(int n) {
    if (n % 4 == 0) return n;
    if (n % 4 == 1) return 1;
    if (n % 4 == 2) return n + 1;
    return 0;
}
int xor_range(int l, int r) {
    return xor_0_n(r) ^ xor_0_n(l - 1);
}
//number of coprime less i
phi[1] = 1;
for(int i = 2; i < N; i++) {
    int p = spf[i];
    int x = i / p;

    if(x % p == 0) phi[i] = phi[x] * p;
    else
    phi[i] = phi[x] * (p - 1);
}