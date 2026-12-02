struct Tr {
    using S = pair<int, int>; using F = int;
    static S op(S a, S b) { return {a.first + b.first, a.second+b.second}; }
    static S e() { return {0, 0}; }
    static S mapping(int f, S x) { return {f*x.second+x.first, x.second}; }
    static int composition(int f, int g) { return f + g; }
    static int id() { return 0; }
};//add(!) and sum(?)

template<class Tr> struct SegTree {
    using S = typename Tr::S;
    using F = typename Tr::F;
    int n; vector<S> t;
    vector<F> lz; vector<char> has;

    SegTree(const vector<S>& a) : n(1) {
        while (n < (int)a.size()) n <<= 1;
        t.assign(2*n, Tr::e());
        lz.assign(n, Tr::id());
        has.assign(n, 0);
        for (int i = 0; i < (int)a.size(); i++) t[n+i] = a[i];
        for (int i = n-1; i; i--) t[i] = Tr::op(t[2*i], t[2*i+1]);
    }
    void apply(int v, F f) {
        t[v] = Tr::mapping(f, t[v]);
        if (v < n) lz[v] = has[v] ? Tr::composition(f, lz[v]) : f, has[v] = 1;
    }
    void push(int v) {
        if (!has[v]) return;
        apply(2*v, lz[v]);
        apply(2*v+1, lz[v]);
        has[v] = 0;
    }
    void upd(int v, int l, int r, int ql, int qr, F f) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) { apply(v, f); return; }
        push(v); int m = (l+r) >> 1;
        upd(2*v, l, m, ql, qr, f);
        upd(2*v+1, m, r, ql, qr, f);
        t[v] = Tr::op(t[2*v], t[2*v+1]);
    }
    S res(int v, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return Tr::e();
        if (ql <= l && r <= qr) return t[v];
        push(v); int m = (l+r) >> 1;
        return Tr::op(res(2*v, l, m, ql, qr), res(2*v+1, m, r, ql, qr));
    }
    void upd(int l, int r, F f) { upd(1, 0, n, l, r, f); }
    S res(int l, int r) { return res(1, 0, n, l, r); }
    S res(int i) { return res(i, i+1); }
};

/*
Adapt only "Tr" to your task.
necessary: (op, e)-monoid, 
(composition, id)-monoid that acts (with mapping) on first monoid
t - data, lz - lazy. Path from 1 to i correctly calculate ans[i] (lz+...+lz+t)
before using lz -- check has[i]
dont use lz[i] in calculation t[i]
*/
