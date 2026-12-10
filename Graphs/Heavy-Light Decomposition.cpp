struct HLD {
    vector<int> p, dep, sz, heavy, head, pos, at;

    HLD(vector<vector<int>> &g, int root = 0) {
        int n = g.size(), timer = 0;
        p.assign(n, -1); dep.resize(n); sz.assign(n, 1);
        heavy.assign(n, -1);
        head.resize(n); pos.resize(n); at.resize(n);

        vector<int> q{root};
        for (int i = 0; i < n; i++) {
            int v = q[i];
            for (int u : g[v]) if (u != p[v])
                p[u] = v, dep[u] = dep[v] + 1, q.push_back(u);
        }
        for (int i = n - 1; i; i--) {
            int v = q[i], a = p[v];
            sz[a] += sz[v];
            if (heavy[a] == -1 || sz[v] > sz[heavy[a]]) heavy[a] = v;
        }
        vector<int> st{root};
        while (!st.empty()) {
            int h = st.back(); st.pop_back();
            for (int v = h; v != -1; v = heavy[v]) {
                head[v] = h; pos[v] = timer; at[timer++] = v;
                for (int u : g[v]) if (p[u] == v && u != heavy[v])
                    st.push_back(u);
            }
        }
    }
    int lca(int u, int v) {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            u = p[head[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    template<class F>
    void path(int u, int v, F f, bool edges = false) {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) swap(u, v);
            f(pos[head[u]], pos[u] + 1);
            u = p[head[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        if (pos[u] + edges <= pos[v])
            f(pos[u] + edges, pos[v] + 1);
    }
};

/*
Input: a nonempty undirected tree, 0-based vertices.
pos[v]: position of v in the segment tree.
at[i]: vertex at position i.
Subtree of v: [pos[v], pos[v] + sz[v]).

path(u,v,f): call f(l,r) for disjoint intervals covering the path.
Intervals are [l,r); their order does NOT follow u -> v.
Suitable for path updates and commutative queries.

For edge values, store edge (p[v],v) at pos[v].
Use path(u,v,f,true): the LCA position is excluded.
Edges inside v's subtree: [pos[v]+1, pos[v]+sz[v]).

Build: O(n), no recursion. Memory: O(n).
lca: O(log n). path: O(log n) calls to f.
With a segment tree: O(log^2 n) per path operation.
*/

// HLD h(g);
// vector<Tr::S> b(n);
// for (int v = 0; v < n; v++) b[h.pos[v]] = {a[v], 1};
// SegTree<Tr> st(b);
//
// int ans = 0;
// h.path(u, v, [&](int l, int r) { ans += st.res(l, r).first; });
// h.path(u, v, [&](int l, int r) { st.upd(l, r, delta); });
//
// auto subtree = st.res(h.pos[v], h.pos[v] + h.sz[v]);
