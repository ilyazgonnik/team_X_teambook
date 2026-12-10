struct Aho {
    struct Node { int32_t go[26]{}, link = 0; };
    vector<Node> t{1};
    vector<int> order{0};

    int add(string s) {
        int v = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (!t[v].go[c]) {
                t[v].go[c] = t.size();
                t.emplace_back();
            }
            v = t[v].go[c];
        }
        return v;
    }
    void build() {
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (int c = 0; c < 26; c++) {
                int u = t[v].go[c];
                if (u) {
                    t[u].link = v ? t[t[v].link].go[c] : 0;
                    order.push_back(u);
                } else t[v].go[c] = t[t[v].link].go[c];
            }
        }
    }
    vector<int> count(string s) {
        vector<int> cnt(t.size());
        int v = 0;
        for (char c : s) v = t[v].go[c - 'a'], cnt[v]++;
        for (int i = (int)order.size() - 1; i; i--) {
            int u = order[i];
            cnt[t[u].link] += cnt[u];
        }
        return cnt;
    }
};

/*
Alphabet: 'a'..'z'. Patterns must be nonempty.
add(s): insert a pattern and return its terminal state.
Add all patterns, then call build() exactly once.
Do not insert patterns after build().

count(text): return occurrence counts indexed by state.
For a pattern with terminal state id, its answer is cnt[id].
Overlapping matches are counted. Duplicate patterns share an id.
count() can be called for multiple texts independently.

After build(), t[v].go[c] is a complete automaton transition.
t[v].link is the failure link; useful for automaton DP.

S = number of states.
Build: O(26*S). count: O(|text| + S). Memory: O(26*S).
*/

// Aho ac;
// int a = ac.add("aba"), b = ac.add("ba");
// ac.build();
// auto cnt = ac.count("ababa");
// cnt[a];  // 2
// cnt[b];  // 2
