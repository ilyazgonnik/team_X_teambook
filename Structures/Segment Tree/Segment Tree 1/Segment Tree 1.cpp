//Support the fact: "sum" on paths from vertices=leafs are REAL values of the leafs.
template <class T>
struct SegTree1{                    
    int n;
    vector<T> t;

    T e(){
        .return 0;//+
        .return inf;//min
        .return -inf;//max
        .return 0;//gcd
        .return 1;//multiplcation by modulo
    }
    T op(T a, T b){
        .return (a+b);   //+
        .return min(a, b);//min
        .return max(a, b);//max
        .return gcd(a, b);//gcd
        .return (a*b)%mod;//multiplcation by modulo
    }

    SegTree1(vector<T>& a) : n(a.size()), t(2 * n, e()) {
        for (int i = 0; i < n; i++) t[n + i] = a[i];
    }

    void upd(int l, int r, T v) {
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) t[l] = op(t[l], v), ++l;
            if (r & 1) --r, t[r] = op(t[r], v);
        }
    }

    T res(int i) {
        T res = e();
        for (i += n; i; i >>= 1) res = op(res, t[i]);
        return res;
    }
};
