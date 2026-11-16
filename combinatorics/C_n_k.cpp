const int MM=;
int po(int a,int b){
    int res=1;
    while(b) {if(b & 1) {res=(res*a)%mod;--b;} else {a=(a*a)%mod;b>>=1;}} return res;
}
vector<int> fact(MM);
vector<int> revfact(MM);
int bin(int n, int k){
    if(k<0 || k>n) return 0;
    int ans=(revfact[n-k]*revfact[k])%mod;
    ans*=fact[n];
    return (ans%mod);
}

\\in main:
fact[0]=1; revfact[0]=1;
for(int i=1;i<MM;i++){
    fact[i]=(fact[i-1]*i)%mod;
    revfact[i]=po(fact[i], mod-2);
}
