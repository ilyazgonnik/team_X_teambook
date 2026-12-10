pair<int,vector<int>> max_profit(vector<pair<int,int>> &a) {
    int n = a.size(), profit = 0;
    vector<int> id(n), ans;
    vector<char> take(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) {
        return a[i].first < a[j].first;
    });

    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> q;
    for (int i : id) if (a[i].second > 0) {
        profit += a[i].second; take[i] = 1;
        q.push({a[i].second, i});
        if ((int)q.size() > a[i].first) {
            auto [w, j] = q.top(); q.pop();
            profit -= w; take[j] = 0;
        }
    }
    for (int i : id) if (take[i]) ans.push_back(i);
    return {profit, ans};
}

/*
a[i] = {deadline, profit}, deadline is a nonnegative integer.
EVERY job takes exactly one unit of time.
All jobs are available at time 0.

Returns {maximum profit, job indices in execution order}.
The selected jobs finish at times 1, 2, ..., order.size().
Jobs with nonpositive profit are skipped.
Profit sums must fit int.

Time: O(n log n). Memory: O(n).
*/

// vector<pair<int,int>> a = {{1,20}, {2,50}, {2,10}, {3,30}};
// auto [profit, order] = max_profit(a);
// profit == 100; order == vector<int>({0,1,3});
