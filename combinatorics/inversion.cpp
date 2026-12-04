#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>

using namespace std;
using namespace __gnu_pbds;

#define int long long

using oset = tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag, tree_order_statistics_node_update>;

int count_inv(vector<int>& a) {
    oset s;
    int inv = 0;
    for (int i = 0; i < a.size(); ++i) {
        inv += s.size() - s.order_of_key({a[i], i});
        s.insert({a[i], i});
    }
    return inv;
}
