struct Fenwick2D {
    int n, m;
    vector<vector<int>> t;

    Fenwick2D(int n, int m): n(n), m(m), t(n, vector<int>(m)) {}

    void add(int x, int y, int v) {
        for (int i = x; i < n; i |= i + 1)
            for (int j = y; j < m; j |= j + 1)
                t[i][j] += v;
    }
    int sum(int x, int y) {
        int ans = 0;
        for (int i = x - 1; i >= 0; i = (i & (i + 1)) - 1)
            for (int j = y - 1; j >= 0; j = (j & (j + 1)) - 1)
                ans += t[i][j];
        return ans;
    }
    int sum(int x1, int y1, int x2, int y2) {
        return sum(x2, y2) - sum(x1, y2)
             - sum(x2, y1) + sum(x1, y1);
    }
};

/*
0-based Fenwick tree on an initially zero n*m matrix.
add(x, y, v): a[x][y] += v.
sum(x, y): sum over [0,x) * [0,y).
sum(x1, y1, x2, y2): sum over [x1,x2) * [y1,y2).
Point assignment: add(x, y, new_value - old_value).
Operations: O(log n * log m). Memory and initialization: O(n*m).
*/

// Fenwick2D f(4, 5);
// f.add(1, 2, 7);
// f.sum(0, 1, 3, 4);  // 7
// f.add(1, 2, -2);
// f.sum(4, 5);        // 5
