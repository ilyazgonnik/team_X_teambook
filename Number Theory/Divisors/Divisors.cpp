int number_div(int n){
    if(n<2) return 1;   
    auto v=factorization(n);
    int ans=1;
    for(auto [p, k]: v)    ans*=(k+1);
    return ans;
}

vector<int> all_div(int n){
    vector<int> d{1};
    for(auto [p,e] : factorization(n))
        for(int s=d.size(), q=p; e--; q*=p)
            for(int i=0; i<s; i++)
                d.push_back(d[i]*q);
    sort(all(d));
    return d;
}
