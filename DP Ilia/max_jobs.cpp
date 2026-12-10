vector<int> max_jobs(vector<pair<int,int>> &a) {
    int n = a.size(), time = 0;
    vector<int> id(n), ans;
    vector<char> take(n);
    iota(id.begin(), id.end(), 0);
    sort(id.begin(), id.end(), [&](int i, int j) {
        return a[i].second < a[j].second;
    });

    priority_queue<pair<int,int>> q;
    for (int i : id) {
        time += a[i].first; take[i] = 1;
        q.push({a[i].first, i});
        if (time > a[i].second) {
            auto [t, j] = q.top(); q.pop();
            time -= t; take[j] = 0;
        }
    }
    for (int i : id) if (take[i]) ans.push_back(i);
    return ans;
}

/*
a[i] = {duration, deadline}, both nonnegative.
All jobs are available at time 0.
Returns a maximum-cardinality feasible subset:
0-based job indices in execution order, without idle time.

Only the number of completed jobs is maximized.
Time sums must fit int.
Time: O(n log n). Memory: O(n).
*/

// vector<pair<int,int>> a = {{3,3}, {2,4}, {1,5}, {2,6}};
// auto order = max_jobs(a); // {1,2,3}
// Completion times: 2, 3, 5.
