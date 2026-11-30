vector<pair<int,int>> Kuhn(vector<vector<int>>&g){
    int n=g.size(),t=0;
    vector<int>m(n,-1),v(n),c(n,-1),s;
    auto K=[&](auto&K,int x)->bool{
        if(v[x]==t)return 0;v[x]=t;
        for(int y:g[x])if(m[y]<0||K(K,m[y]))return m[y]=x,1;
        return 0;
    };
    for(int i=0;i<n;i++)if(c[i]<0)
        for(c[i]=0,s={i};s.size();){
            int x=s.back();s.pop_back();
            if(!c[x])++t,K(K,x);
            for(int y:g[x])if(c[y]<0)c[y]=!c[x],s.push_back(y);
        }
    vector<pair<int,int>>r;
    for(int i=0;i<n;i++)if(m[i]+1)r.emplace_back(m[i],i);
    return r;
}
