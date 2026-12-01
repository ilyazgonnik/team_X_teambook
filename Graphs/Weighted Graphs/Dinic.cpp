int DINIC(vector<vector<pair<int,int>>>& g, int s, int t) {
    if (s == t) return -1;
    int n = g.size(), r = 0;
    vector<int> to, cp, nx, hd(n, -1), l(n), it;
    auto ae = [&](int u, int v, int c) {
        to.push_back(v); cp.push_back(c);
        nx.push_back(hd[u]); hd[u] = to.size() - 1;
        to.push_back(u); cp.push_back(0);
        nx.push_back(hd[v]); hd[v] = to.size() - 1;
    };
    for (int u = 0; u < n; ++u)
        for (auto [v, c] : g[u]) ae(u, v, c);
    vector<int> q(n);
    auto dfs = [&](auto& self, int u, int f) -> int {
        if (u == t) return f;
        for (int &e = it[u]; e != -1; e = nx[e])
            if (cp[e] && l[to[e]] == l[u] + 1) {
                int x = self(self, to[e], min(f, cp[e]));
                if (x) return cp[e] -= x, cp[e ^ 1] += x, x;
            }
        return 0;
    };
 
    while (true) {
        fill(all(l), -1); l[s] = 0;
        int qh = 0, qt = 0; q[qt++] = s;
        while (qh < qt) {
            int u = q[qh++];
            for (int e = hd[u]; e != -1; e = nx[e])
                if (cp[e] && l[to[e]] < 0) l[to[e]] = l[u] + 1, q[qt++] = to[e];
        }
        if (l[t] < 0) break;
 
        it = hd;
        while (int f = dfs(dfs, s, INT_MAX)) r += f;
    }
    return r;
}
//V^2E/10;
//E\sqrt{V} -- on bipartite graphs
/* HOW TO GET THE FLOW AFTER DINIC:
1.add global variable (before DINIC): vector<vector<int>> dinic_flow;
2.add before "return r;" (and after while(true){}):
dinic_flow.assign(n, {});
int k = 0;
for (int u = 0; u < n; ++u) {
    dinic_flow[u].resize(g[u].size());
    for (int i = 0; i < (int)g[u].size(); ++i, ++k)
        dinic_flow[u][i] = cp[2*k + 1];  
} */
