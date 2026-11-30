vector<pair<int,int>> factorization(int n){
    vector<pair<int,int>> ans;
    for(auto p : pr){
        if(p*p > n) break;
        if(n%p == 0) ans.push_back({p,0});
        while(n%p == 0) n /= p, ++ans.back().second;
    }
    if(n > 1) ans.push_back({n,1});
    return ans;
}
