template<class G>
int first(int v, int l, int r, int ql, int qr, S &acc, G &ok) {
    if (qr <= l || r <= ql) return -1;
    if (ql <= l && r <= qr) {
        S cur = Tr::op(acc, t[v]);
        if (!ok(cur)) { acc = cur; return -1; }
        if (r - l == 1) return r;
    }
    push(v); int m = (l + r) / 2;
    int ans = first(2 * v, l, m, ql, qr, acc, ok);
    return ans != -1 ? ans
         : first(2 * v + 1, m, r, ql, qr, acc, ok);
}
template<class G>
int first(int l, int r, G ok) {
    S acc = Tr::e();
    return ok(acc) ? l : first(1, 0, n, l, r, acc, ok);
}

/*
Insert these methods into SegTree.

first(l, R, ok): smallest r in [l, R] such that ok(res(l, r)).
Returns -1 if no such r exists.
Returns l if ok(Tr::e()) is true: the empty range qualifies.

The result is an exclusive right endpoint, NOT an element index.
Use r - 1 for the element that first makes the condition true.

Requirement: ok(res(l, r)) must never change from true to false
as r increases. The predicate must have no side effects.
Time: O(log n), assuming O(1) op and ok.

N below is the original array size, not the padded st.n.
*/

// First r such that sum(l, r) >= value:
// All elements must be nonnegative, including after updates.
// int r = st.first(l, N, [&](auto x) {
//     return x.first >= value;
// });
//
// Example: a = {2, 1, 4, 3}, l = 1, value = 5.
// r = 4: sum(1, 3) = 5? No: 1 + 4 = 5, so r = 3.
//
// k-th one at or after l in a binary array; k >= 1:
// int r = st.first(l, N, [&](auto x) { return x.first >= k; });
// int pos = r == -1 ? -1 : r - 1;
//
// With Tr storing scalar maximum: first a[pos] >= value.
// int r = st.first(l, N, [&](auto x) { return x >= value; });
// int pos = r == -1 ? -1 : r - 1;
//
// With Tr storing scalar minimum: first a[pos] <= value.
// int r = st.first(l, N, [&](auto x) { return x <= value; });
// int pos = r == -1 ? -1 : r - 1;
