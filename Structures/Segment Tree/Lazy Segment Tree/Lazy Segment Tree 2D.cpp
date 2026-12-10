template<class T> struct SegTree2D {
    int n, m;
    vector<vector<T>> t;

    T e() { return 0; }
    T op(T a, T b) { return a + b; }

    SegTree2D(vector<vector<T>> &a): n(a.size()), m(a[0].size()),
                                   t(2 * n, vector<T>(2 * m, e())) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                t[i + n][j + m] = a[i][j];

        for (int i = n; i < 2 * n; i++)
            for (int j = m - 1; j; j--)
                t[i][j] = op(t[i][2 * j], t[i][2 * j + 1]);

        for (int i = n - 1; i; i--)
            for (int j = 1; j < 2 * m; j++)
                t[i][j] = op(t[2 * i][j], t[2 * i + 1][j]);
    }
    void set(int x, int y, T v) {
        t[x += n][y += m] = v;
        for (; x; x >>= 1) {
            if (x < n) t[x][y] = op(t[2 * x][y], t[2 * x + 1][y]);
            for (int j = y >> 1; j; j >>= 1)
                t[x][j] = op(t[x][2 * j], t[x][2 * j + 1]);
        }
    }
    T row(int x, int l, int r) {
        T ans = e();
        for (l += m, r += m; l < r; l >>= 1, r >>= 1) {
            if (l & 1) ans = op(ans, t[x][l++]);
            if (r & 1) ans = op(ans, t[x][--r]);
        }
        return ans;
    }
    T res(int x1, int y1, int x2, int y2) {
        T ans = e();
        for (x1 += n, x2 += n; x1 < x2; x1 >>= 1, x2 >>= 1) {
            if (x1 & 1) ans = op(ans, row(x1++, y1, y2));
            if (x2 & 1) ans = op(ans, row(--x2, y1, y2));
        }
        return ans;
    }
};

/*
2D segment tree. Input matrix must be nonempty and rectangular.
All coordinates are 0-based.
set(x, y, v): a[x][y] = v.
res(x1, y1, x2, y2): query [x1,x2) * [y1,y2).
row(v, l, r): internal query over y for an outer node v.

op must be associative AND commutative; e() must be its identity.
Examples:
sum: op(a,b) = a+b,      e() = 0.
min: op(a,b) = min(a,b), e() = +INF.
max: op(a,b) = max(a,b), e() = -INF.
gcd: op(a,b) = gcd(a,b), e() = 0.

Build: O(n*m). Memory: 4*n*m values.
Point updates and rectangle queries: O(log n * log m).
*/

// vector<vector<int>> a = {{1, 2, 3}, {4, 5, 6}};
// SegTree2D<int> st(a);
// st.res(0, 1, 2, 3);  // 16
// st.set(1, 2, 10);
// st.res(0, 1, 2, 3);  // 20
