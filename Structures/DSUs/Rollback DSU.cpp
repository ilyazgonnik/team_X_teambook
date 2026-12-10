struct RollbackDSU {
    vector<int> p, sz, h;
    int comps;

    RollbackDSU(int n): p(n), sz(n, 1), comps(n) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int v) {
        while (v != p[v]) v = p[v];
        return v;
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        h.push_back(b);
        p[b] = a; sz[a] += sz[b]; comps--;
        return true;
    }
    int size(int v) { return sz[find(v)]; }
    int snapshot() { return h.size(); }
    void rollback(int t) {
        while ((int)h.size() > t) {
            int b = h.back(); h.pop_back();
            sz[p[b]] -= sz[b]; p[b] = b; comps++;
        }
    }
};

/*
Rollback DSU: union by size, WITHOUT path compression.
Vertices are 0-based.

find(v): representative of v's component.
unite(a, b): merge components; return false if already connected.
size(v): size of v's component.
comps: current number of components.
snapshot(): save the current history position.
rollback(t): undo all successful merges after snapshot t.

Failed merges do not change history.
Snapshots must belong to the current history:
after rollback, snapshots from the discarded future are invalid.
rollback(0) restores n isolated vertices.

Uses: offline dynamic connectivity (segment tree over time),
DFS/backtracking with temporary component merges.

find / unite / size: O(log n).
snapshot: O(1). rollback: O(number of undone merges).
Memory: O(n).
*/

// RollbackDSU d(5);
// d.unite(0, 1);
// int t = d.snapshot();
//
// d.unite(1, 2);
// d.unite(0, 2);           // false: already connected
// d.size(0);              // 3
// d.comps;                // 3
//
// d.rollback(t);
// d.find(0) == d.find(1);  // true
// d.find(0) == d.find(2);  // false
// d.size(0);              // 2
// d.comps;                // 4
//
// Typical DFS usage:
// int t = d.snapshot();
// for (auto [u, v] : edges) d.unite(u, v);
// ... process queries / recurse ...
// d.rollback(t);
