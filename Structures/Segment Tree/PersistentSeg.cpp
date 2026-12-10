struct PersistentSeg {
    struct Node {
        int32_t l = 0, r = 0;
        int sum = 0;
    };
    vector<Node> t{{}};
    int n;
    PersistentSeg(int n): n(n) {}

    int add(int v, int p, int x, int l, int r) {
        int u = t.size();
        t.push_back(t[v]); t[u].sum += x;
        if (r - l > 1) {
            int m = (l + r) / 2;
            if (p < m) t[u].l = add(t[u].l, p, x, l, m);
            else t[u].r = add(t[u].r, p, x, m, r);
        }
        return u;
    }
    int sum(int v, int ql, int qr, int l, int r) {
        if (!v || qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return t[v].sum;
        int m = (l + r) / 2;
        return sum(t[v].l, ql, qr, l, m)
             + sum(t[v].r, ql, qr, m, r);
    }
    int kth(int a, int b, int k, int l, int r) {
        if (r - l == 1) return l;
        int m = (l + r) / 2;
        int cnt = t[t[b].l].sum - t[t[a].l].sum;
        if (k < cnt) return kth(t[a].l, t[b].l, k, l, m);
        return kth(t[a].r, t[b].r, k - cnt, m, r);
    }
    int add(int v, int p, int x = 1) {
        return add(v, p, x, 0, n);
    }
    int sum(int v, int l, int r) {
        return sum(v, l, r, 0, n);
    }
    int kth(int a, int b, int k) {
        return kth(a, b, k, 0, n);
    }
};

/*
Domain: [0,n), n > 0. Root 0 is the all-zero version.
add(root,p,x): return a NEW root with value[p] increased by x.
The old version remains unchanged.
sum(root,l,r): sum on [l,r) in that version.

kth(a,b,k): coordinate of the 0-based k-th item in version b-a.
Requires nonnegative frequencies at every coordinate in b-a
and 0 <= k < t[b].sum - t[a].sum.

Each update: O(log n) time and new nodes.
Each query: O(log n). No full initial tree is needed.
*/

// Prefix histograms; a[i] is compressed into [0,sigma).
// PersistentSeg st(sigma);
// vector<int> root(n + 1);
// for (int i = 0; i < n; i++)
//     root[i + 1] = st.add(root[i], a[i]);
//
// st.kth(root[l], root[r], k); // k-th smallest in a[l..r), 0-based
//
// Count values in [lo,hi) among a[l..r):
// st.sum(root[r], lo, hi) - st.sum(root[l], lo, hi);
//
// For original values, decompress the coordinate returned by kth.
