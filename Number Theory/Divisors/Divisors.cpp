int number_div(int n){
    if(n<2) return 1;   
    auto v=factorization(n);
    int ans=1;
    for(auto pp: v)    ans*=(pp.second+1);
    return ans;
}

vector<int> all_div(int n){
    auto v=factorization(n);
    int k=v.size();
    vector<int> index(k); int d=1;
    vector<int> max_ind(k);
    for(int i=0;i<k;i++)    max_ind[i]=v[i].second;
    vector<int> ans = {1};
    while(max_ind!=index){
        int i=0;
        while(true){
            if(index[i]<max_ind[i]){
                index[i]++;
                d*=v[i].first;
                break;
            }
            else{
                while(index[i]>0){
                    d/=v[i].first;
                    index[i]--;
                }
                i++;
            }
        }
        ans.push_back(d);
    }
    sort(all(ans));
    return ans;
}
