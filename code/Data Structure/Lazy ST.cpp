class ST {
    struct Node {
        int mn, cnt;
        Node(int _mn=INF,int _cnt=0) {
            mn=_mn;
            cnt=_cnt;
        }
    };
    using Update=int;
    const Node ID=Node(INF,0);
    Node Merge(Node L,Node R) {
        Node res;
        if(L.mn<R.mn) return L;
        if(R.mn<L.mn) return R;
        res.mn=L.mn;
        res.cnt=L.cnt+R.cnt;
        return res;
    }
    void Apply(int ind,int low,int high,Update val) {
        seg[ind].mn+=val;
        if(low!=high) {
            lazy[ind*2+1]+=val;
            lazy[ind*2+2]+=val;
        }
    }
    // no change
    vector<Node> seg;
    vector<Update> lazy;
    public:
    ST(int n) {
        seg.assign(4*n+5,ID);
        lazy.assign(4*n+5,0);
    }
    void build(int ind,int low,int high,vector<Node> &arr) {
        if(low==high) {
            seg[ind]=arr[low];
            return;
        }
        int mid=(low+high)>>1;
        build(ind*2+1,low,mid,arr);
        build(ind*2+2,mid+1,high,arr);
        seg[ind]=Merge(seg[ind*2+1],seg[ind*2+2]);
    }
    void push(int ind,int low,int high) {
        if(lazy[ind]==0) return;
        Apply(ind,low,high,lazy[ind]);
        lazy[ind]=0;
    }
    Node query(int ind,int low,int high,int l,int r) {
        push(ind,low,high);
        if(high<l || low>r) return ID;
        if(low>=l && high<=r) return seg[ind];
        int mid=(low+high)>>1;
        Node left=query(ind*2+1,low,mid,l,r);
        Node right=query(ind*2+2,mid+1,high,l,r);
        return Merge(left,right);
    }
    void update(int ind,int low,int high,int l,int r,Update val) {
        push(ind,low,high);
        if(high<l || low>r) return;
        if(low>=l && high<=r) {
            lazy[ind]+=val;
            push(ind,low,high);
            return;
        }
        int mid=(low+high)>>1;
        update(ind*2+1,low,mid,l,r,val);
        update(ind*2+2,mid+1,high,l,r,val);
        seg[ind]=Merge(seg[ind*2+1],seg[ind*2+2]);
    }
};
class ST {
    struct Node {
        long long val;
        Node(long long _val=0) : val(_val) {}
    };
    const Node ID=Node(0);
    Node MakeNode(long long x) {
        return Node(x);
    }
    Node Merge(Node L,Node R) {
        return Node(L.val+R.val);
    }
    vector<Node> seg;
    public:
    ST(int n) {
        seg.assign(4*n+5,ID);
    }
    void build(int ind,int low,int high,vector<long long> &a) {
        if(low==high) {
            seg[ind]=MakeNode(a[low]);
            return;
        }
        int mid=(low+high)>>1;
        build(ind*2+1,low,mid,a);
        build(ind*2+2,mid+1,high,a);
        seg[ind]=Merge(seg[ind*2+1],seg[ind*2+2]);
    }
    Node query(int ind,int low,int high,int l,int r) {
        if(high<l || low>r) return ID;
        if(low>=l && high<=r) return seg[ind];
        int mid=(low+high)>>1;
        Node left=query(ind*2+1,low,mid,l,r);
        Node right=query(ind*2+2,mid+1,high,l,r);
        return Merge(left,right);
    }
    void update(int ind,int low,int high,int pos,long long val) {
        if(low==high) {
            seg[ind]=MakeNode(val);
            return;
        }
        int mid=(low+high)>>1;
        if(pos<=mid) update(ind*2+1,low,mid,pos,val);
        else
        update(ind*2+2,mid+1,high,pos,val);
        seg[ind]=Merge(seg[ind*2+1],seg[ind*2+2]);
    }
};