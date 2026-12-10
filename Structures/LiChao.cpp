struct LiChao {
    struct Line {
        int k, b;
        int get(int x) { return k * x + b; }
    };
    struct Node {
        Line f;
        Node *l = 0, *r = 0;
        Node(Line f): f(f) {}
    };
    Node *root = 0;
    int L, R;
    LiChao(int l, int r): L(l), R(r) {}

    void add(Line f, Node *&t, int l, int r) {
        if (!t) { t = new Node(f); return; }
        int m = l + (r - l) / 2;
        bool left = f.get(l) < t->f.get(l);
        bool mid = f.get(m) < t->f.get(m);
        if (mid) swap(f, t->f);
        if (r - l == 1) return;
        if (left != mid) add(f, t->l, l, m);
        else add(f, t->r, m, r);
    }
    int get(int x, Node *t, int l, int r) {
        if (!t) return LLONG_MAX;
        int ans = t->f.get(x), m = l + (r - l) / 2;
        if (r - l == 1) return ans;
        return min(ans, x < m ? get(x, t->l, l, m)
                              : get(x, t->r, m, r));
    }
    void add(int k, int b) { add({k, b}, root, L, R); }
    int get(int x) { return get(x, root, L, R); }
};

/*
Dynamic Li Chao tree for minimum queries.
LiChao(L, R): integer query domain [L, R), L < R.
add(k, b): insert the line y = k*x + b.
get(x): minimum value at x over all inserted lines.
An empty tree returns LLONG_MAX.

Insertion order and query order are arbitrary.
Equal slopes and duplicate lines are allowed.
R-L, k*x and k*x+b must fit in int throughout the domain.

Time per operation: O(1 + log(R-L)).
Memory: O(q), where q is the number of inserted lines.
Each insertion allocates at most one node.

For maximum queries:
- In add, change the two line-value comparisons from < to >.
- In get, replace min with max and LLONG_MAX with LLONG_MIN.
*/

// LiChao lc(-1000000000, 1000000001);
// lc.add(2, 3);   // y = 2*x + 3
// lc.add(-1, 5);  // y = -x + 5
// lc.get(0);     // 3
// lc.get(4);     // 1
// lc.add(0, -2);
// lc.get(4);     // -2

/*
DP optimization:
dp[i] = min over j < i of (dp[j] + b[j]*a[i]).
All a[i] must lie in [L, R).
*/

// LiChao lc(L, R);
// lc.add(b[0], dp[0]);
// for (int i = 1; i < n; i++) {
//     dp[i] = lc.get(a[i]);
//     lc.add(b[i], dp[i]);
// }
