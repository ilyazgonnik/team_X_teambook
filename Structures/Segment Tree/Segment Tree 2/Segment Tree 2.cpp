template <class T>
struct SegTree {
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

    SegTree(vector<T>& a) : n(a.size()), t(2 * n, e()) {
        for (int i = 0; i < n; i++) t[n + i] = a[i];
        for (int i = n - 1; i > 0; i--) t[i] = op(t[2 * i], t[2 * i + 1]);
    }

    void set(int i, T v) {
        t[i += n] = v;
        for (i >>= 1; i; i >>= 1) t[i] = op(t[2 * i], t[2 * i + 1]);
    }

    T res(int l, int r){
        T resL = e(), resR = e();
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resL = op(resL, t[l++]);
            if (r & 1) resR = op(t[--r], resR);
        }
        return op(resL, resR);
    }//  [l, r)
};
//SegTree st(a);
