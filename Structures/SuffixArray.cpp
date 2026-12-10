struct SuffixArray {
    int n;
    vector<int> sa, rank, lcp;
    vector<vector<int>> c;

    SuffixArray(string s): n(s.size()), sa(n + 1),
                          c(1, vector<int>(n + 1)) {
        int N = n + 1;
        iota(sa.begin(), sa.end(), 0);
        for (int i = 0; i < n; i++) c[0][i] = (unsigned char)s[i] + 1;
        sort(sa.begin(), sa.end(), [&](int a, int b) {
            return c[0][a] < c[0][b];
        });
        for (int k = 1; k < N; k *= 2) {
            auto &r = c.back();
            vector<int> p(N), t(N), cnt(max<int>(N, 257));
            for (int x : r) cnt[x]++;
            for (int i = 1; i < (int)cnt.size(); i++)
                cnt[i] += cnt[i - 1];
            for (int i = N - 1; i >= 0; i--) {
                int x = (sa[i] - k + N) % N;
                p[--cnt[r[x]]] = x;
            }
            for (int i = 1; i < N; i++) {
                int a = p[i - 1], b = p[i];
                t[b] = t[a] + (r[a] != r[b] ||
                              r[(a + k) % N] != r[(b + k) % N]);
            }
            sa.swap(p); c.push_back(move(t));
        }
        sa.erase(sa.begin());
        rank.resize(n); lcp.resize(n ? n - 1 : 0);
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        for (int i = 0; i + 1 < n; i++)
            lcp[i] = get_lcp(sa[i], sa[i + 1]);
    }
    int get_lcp(int i, int j) {
        if (i == j) return n - i;
        int ans = 0;
        for (int k = (int)c.size() - 1; k >= 0; k--) {
            int d = (int)1 << k;
            if (max(i, j) + d <= n && c[k][i] == c[k][j])
                ans += d, i += d, j += d;
        }
        return ans;
    }
};

/*
Suffix array with LCP queries. All positions are 0-based.
Characters are compared as unsigned bytes.

sa[k]: starting position of the k-th smallest suffix.
rank[i]: position of suffix s[i..n) in sa.
lcp[k]: LCP length of suffixes sa[k] and sa[k+1].
get_lcp(i, j): LCP length of s[i..n) and s[j..n).
Position n denotes the empty suffix.

c stores equivalence classes for lengths 1, 2, 4, ...
These classes allow LCP queries without a separate RMQ.

Build: O(n log n). Memory: O(n log n).
get_lcp: O(log n), or O(1) when i == j.

Distinct substrings: n*(n+1)/2 - sum(lcp).
Longest repeated substring: max(lcp), or 0 if lcp is empty.
Pattern search: binary search over sa.
*/

// string s = "banana";
// SuffixArray sf(s);
// sf.sa;                  // {5, 3, 1, 0, 4, 2}
// sf.rank;                // {3, 2, 5, 1, 4, 0}
// sf.lcp;                 // {1, 3, 0, 0, 2}
// sf.get_lcp(1, 3);       // 3
// s.substr(1, sf.get_lcp(1, 3)); // "ana"
// sf.get_lcp(2, 2);       // 4
//
// int distinct = sf.n * (sf.n + 1) / 2;
// for (int x : sf.lcp) distinct -= x;
// distinct == 15;
