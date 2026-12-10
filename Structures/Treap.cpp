struct Treap {
    struct Node {
        int val, sum, sz = 1, add = 0;
        uint64_t pri;
        bool rev = 0;
        Node *l = 0, *r = 0;
        Node(int x, uint64_t p): val(x), sum(x), pri(p) {}
    };
    using T = Node*;
    T root = 0;
    mt19937_64 rng{random_device{}()};

    int sz(T t) { return t ? t->sz : 0; }
    int sum(T t) { return t ? t->sum : 0; }
    int size() { return sz(root); }

    void add(T t, int x) {
        if (t) t->val += x, t->sum += x * t->sz, t->add += x;
    }
    void rev(T t) {
        if (t) swap(t->l, t->r), t->rev ^= 1;
    }
    void push(T t) {
        if (t->rev) rev(t->l), rev(t->r), t->rev = 0;
        if (t->add) add(t->l, t->add), add(t->r, t->add), t->add = 0;
    }
    void pull(T t) {
        t->sz = 1 + sz(t->l) + sz(t->r);
        t->sum = t->val + sum(t->l) + sum(t->r);
    }
    void split(T t, int k, T &a, T &b) {
        if (!t) { a = b = 0; return; }
        push(t);
        if (sz(t->l) >= k) split(t->l, k, a, t->l), b = t;
        else split(t->r, k - sz(t->l) - 1, t->r, b), a = t;
        pull(t);
    }
    T merge(T a, T b) {
        if (!a || !b) return a ? a : b;
        if (a->pri > b->pri) {
            push(a); a->r = merge(a->r, b); pull(a); return a;
        }
        push(b); b->l = merge(a, b->l); pull(b); return b;
    }
    void cut(int l, int r, T &a, T &b, T &c) {
        split(root, r, b, c); split(b, l, a, b);
    }
    void insert(int p, int x) {
        T a, b; split(root, p, a, b);
        root = merge(merge(a, new Node(x, rng())), b);
    }
    void erase(int p) {
        T a, b, c; cut(p, p + 1, a, b, c);
        delete b; root = merge(a, c);
    }
    void range_add(int l, int r, int x) {
        T a, b, c; cut(l, r, a, b, c); add(b, x);
        root = merge(merge(a, b), c);
    }
    void reverse(int l, int r) {
        T a, b, c; cut(l, r, a, b, c); rev(b);
        root = merge(merge(a, b), c);
    }
    int range_sum(int l, int r) {
        T a, b, c; cut(l, r, a, b, c); int ans = sum(b);
        root = merge(merge(a, b), c); return ans;
    }
};

/*
Implicit treap: a dynamic array with lazy addition and reversal.
All positions are 0-based; all ranges are [l, r).

insert(p, x): insert x before position p; p = size() appends.
erase(p): remove the element at position p.
range_add(l, r, x): add x to every element in [l, r).
reverse(l, r): reverse [l, r).
range_sum(l, r): sum of [l, r).

split(t, k, a, b): first k elements go to a, the rest to b.
merge(a, b): concatenate two disjoint sequences.
cut(l, r, a, b, c): split root into [0,l), [l,r), [r,size()).
After cut, rebuild root using merge.

Updates, queries, split and merge: expected O(log n).
size(): O(1). Memory: O(n).
Nodes are allocated with new; erase deletes the removed node.
*/

// Treap tr;
// for (int x : {1, 2, 3, 4, 5}) tr.insert(tr.size(), x);
// tr.reverse(1, 4);        // [1, 4, 3, 2, 5]
// tr.range_add(1, 3, 10);  // [1, 14, 13, 2, 5]
// tr.range_sum(0, 3);      // 28
// tr.insert(2, 7);        // [1, 14, 7, 13, 2, 5]
// tr.erase(0);            // [14, 7, 13, 2, 5]
//
// Move [l, r) to the end:
// Treap::T a, b, c;
// tr.cut(l, r, a, b, c);
// tr.root = tr.merge(tr.merge(a, c), b);
